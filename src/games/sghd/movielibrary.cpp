// MOVIE LIBRARY of STEINS;GATE (Steam): 10:20 type 0 (0x436480) / type 1 (0x436540), drawn by 0x436170 while
// GlobalVars[2148] is 9. The script plays the chosen movie (GlobalVars[2301]) and handles the cancel key.

#include "movielibrary.h"

#include <algorithm>
#include <array>

#include "phone.h"
#include "phonerender.h"
#include "../../inputsystem.h"
#include "../../mem.h"
#include "../../profile/dialogue.h"
#include "../../profile/sprites.h"
#include "../../renderer/renderer.h"
#include "../../text/text.h"
#include "../../vm/interface/input.h"
#include "../../vm/vm.h"
#include "../../video/videosystem.h"

namespace Impacto {
namespace SGHD {
namespace MovieLibrary {

using namespace Impacto::Vm::Interface;

namespace {

constexpr int Surface = 0xa2;  // MOVMENU, loaded by the script
constexpr int Count = 12;      // DAT_01640870
constexpr int Rows = 8;
// 0x52b2a8: play number of every entry
constexpr std::array<int, Count> MovieIds = {32, 34, 35, 1, 3, 4, 5, 2, 25, 26, 0, 33};
// hit areas of the screen (table 0x52b478, group 0xb): rows 1..8, the scroll bar 9 and its thumb 10
constexpr float RowX = 333, RowY = 591, RowW = 1443, RowH = 42;
constexpr float BarX = 1791, BarY = 594, BarW = 37, BarH = 337, ThumbH = 100;

std::array<bool, Count> Unlocked{};
int Cursor = 0xff;  // DAT_0164084c
int Scroll = 0;     // DAT_01640854, first shown entry (0..4)
float ThumbOffset = 0;  // DAT_0052b5c8
bool Dragging = false;

bool MouseMode() {
  return Input::CurrentInputDevice == Input::Device::Mouse || Input::CurrentInputDevice == Input::Device::Touch;
}
bool Inside(glm::vec2 p, float x, float y, float w, float h) {
  return p.x >= x && p.x < x + w && p.y >= y && p.y < y + h;
}

void UpdateThumb() { ThumbOffset = (float)(((Scroll * 0x9e) >> 2) * 3 >> 1); }

std::vector<ProcessedTextGlyph> Text(int table, int index, glm::vec2 pos) {
  auto ctx = Vm::ScriptGetTextTableStrAddress(table, index);
  Vm::Sc3Stream stream(&ctx.Buffers[ctx.BufferId][ctx.IpOffset]);
  return TextLayoutPlainLine(stream, std::nullopt, *Profile::Dialogue::DialogueFont, 20 * 1.5f,
                             DialogueColorPair{0xffffff, 0}, 1.0f, pos, TextAlignment::Left);
}

}  // namespace

void Init() {
  Unlocked = {true, true, true, GetFlag(0x38e), GetFlag(0x391), GetFlag(0x392), GetFlag(0x393), GetFlag(0x394),
              GetFlag(0x38f), GetFlag(0x390), true, true};
  ScrWork[2301] = 0xff;
  if (MouseMode()) Cursor = 0xff;
  Dragging = false;
  UpdateThumb();
}

void Update() {
  const bool mouse = MouseMode();
  const glm::vec2 p = Input::CurMousePos;
  const bool click = (PADinputMouseWentDown & PAD1A) != 0;
  bool decide = (PADinputButtonWentDown & PAD1A) != 0;
  if (mouse) {
    Cursor = 0xff;
    if (Input::MouseWheelDeltaY > 0) Scroll = Scroll < 4 ? 0 : Scroll - 4;
    if (Input::MouseWheelDeltaY < 0 && Scroll < 4) Scroll = 4;
    // dragging the thumb (or a touch flick on the list) scrolls in steps of a quarter of the free bar length
    const float free = BarH - ThumbH;
    if (Dragging && !(PADinputMouseIsDown & PAD1A)) Dragging = false;
    if (click && Inside(p, BarX, BarY + ThumbOffset, BarW, ThumbH)) Dragging = true;
    if (Dragging) {
      const float y = std::clamp(p.y - BarY - ThumbH / 2, 0.0f, free);
      Scroll = (int)((free / 4 / 2 + y) / (free / 4));
      UpdateThumb();
      return;
    }
    if (click && Inside(p, BarX, BarY, BarW, BarH)) {
      if (p.y < BarY + ThumbOffset) Scroll = 0;
      if (p.y > BarY + ThumbH + ThumbOffset) Scroll = 4;
    }
    for (int r = 0; r < Rows; r++) {
      if (!Inside(p, RowX, RowY + RowH * r, RowW, RowH)) continue;
      Cursor = r;
      if (click) decide = true;
      break;
    }
  }
  if (Cursor < 0xff && decide && Unlocked[Scroll + Cursor]) {
    ScrWork[2301] = MovieIds[Scroll + Cursor];
    PADinputButtonWentDown &= ~PAD1A;
    PADinputMouseWentDown &= ~PAD1A;
    return;
  }
  if (((PADinputButtonWentDown | PADinputMouseWentDown) & PAD1B) != 0) return;  // the script leaves
  if (PADinputButtonRepeatDown & PAD1UP) {
    if (Cursor == 0xff) {
      Cursor = 0;
    } else if (Cursor < 2 && Scroll != 0) {
      Scroll--;
    } else if (Cursor != 0) {
      Cursor--;
    }
  }
  if (PADinputButtonRepeatDown & PAD1DOWN) {
    if (Cursor == 0xff) {
      Cursor = 0;
    } else if (Cursor > 5 && Scroll < 4) {
      Scroll++;
    } else if (!(Cursor > 5 && Count - 1 <= Scroll + Cursor)) {
      Cursor++;
    }
  }
  UpdateThumb();
}

void Render() {
  if (ScrWork[2148] != 9 || ScrWork[2147] == 0) return;
  using namespace Phone;
  const int a = ScrWork[2147] << 3;
  constexpr float k = 1.5f;  // the routines below give destinations in screen pixels, Spr wants 1280 units
  Spr(Surface, 0, 0, 1920, 1080, 0, 0, a);
  // 0x436030(6): the key guide strip of DATA01
  if (auto it = Profile::SpriteSheets.find("Data"); it != Profile::SpriteSheets.end()) {
    Sprite guide(it->second, 1.0f, 3 * 0x2a + 0x600 + 1.0f, 1534, 40);
    Renderer->DrawSprite(guide, RectF(1, 995, 1534, 40), glm::vec4(1, 1, 1, std::min(a, 256) / 256.0f));
  }
  if (Cursor < 0xff) Spr(Surface, 1.5f, 1081.5f, 1917, 42, 1.5f / k, (Cursor * 0x1c + 0x18a), a);
  Spr(Surface, 1921.5f, 270, 33, 114, 1795.5f / k, ((Scroll * 0x9e) >> 2) + 0x18c, a);
  if (Cursor < 0xff && Unlocked[Scroll + Cursor]) {
    const int u = Scroll + Cursor;
    int sy, sx;
    if (u == 10) {
      sy = 800, sx = -0x53a;
    } else if (u == 11) {
      sy = 800, sx = -0x3d7;
    } else {
      sy = (u >> 1) * 200, sx = (u % 2) * 0x163;
    }
    Spr(Surface, (sx + 0x53b) * 1.5f, (sy + 0x19) * 1.5f, 529.5f, 297, 826.5f / k, 256.5f / k, a);
  }
  for (int i = 0; i < Rows; i++) {
    const int e = Scroll + i;
    const glm::vec2 pos(0x117 * k, (0x18e + 0x1c * i) * k);
    auto glyphs = Unlocked[e] ? Text(5, e, pos) : Text(4, 3, pos);
    Profile::Dialogue::DialogueFont->DrawProcessedText(glyphs, std::min(a, 256) / 256.0f,
                                                        RendererOutlineMode::None);
  }
  // the chosen movie plays over the library (layer 3000, 0x436170 -> 0x417d40)
  if (ScrWork[6330] == 3000) Video::VideoRender(1.0f);
}

}  // namespace MovieLibrary
}  // namespace SGHD
}  // namespace Impacto
