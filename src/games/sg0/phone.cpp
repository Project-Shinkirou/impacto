// Entry points of the STEINS;GATE 0 phone (phone.h) into the translated functions.
#include "phone.h"

#include <algorithm>

#include "phoneglobals.h"
#include "../../inputsystem.h"
#include "../../log.h"
#include "../../debugtools.h"
#include "../../game.h"
#include "../../ui/backlogmenu.h"
#include "../../ui/ui.h"
#include "../../mem.h"
#include "../../vm/vm.h"
#include "../../background2d.h"
#include "../../character2d.h"
#include "../../profile/scriptvars.h"
#include "../../profile/scriptvars.h"
#include "../../renderer/renderer.h"
#include "../../vm/interface/input.h"
#include "../../audio/audiochannel.h"
#include "../../audio/audiosystem.h"

namespace Impacto {
namespace SG0 {
namespace Phone {

using namespace PhoneCode;
using Game::DrawComponentType;

namespace {
int Sw(int offset) { return *reinterpret_cast<int*>(DAT_02ee7660 + offset); }
}  // namespace

void Update(float dt) {}

bool InputTaken() { return LoopFrames > 0; }

// The message window's phone button (hit area 6 / 10 of 0x475860; 0x489d40 of the original's message window input):
// a click on it or the middle button presses the phone button (PADcustom[22]) for the scripts.
void UpdateInput() {
  BeginFrame();
  // flag 1837: the backlog is empty (the original sets it from its backlog every frame, 0x48a6d0)
  if (UI::BacklogMenuPtr) SetFlag(0x72d, UI::BacklogMenuPtr->IsEmpty());
  CaptureInput();
  if (InputTaken()) {  // the phone's clicks and wheel are not the scene's
    LoopFrames--;
    ClearMouse();
    Input::MouseWheelDeltaY = 0;
    return;
  }
  *reinterpret_cast<uint8_t*>(Sg0Emu::At(0x02edac92)) = 0;
  if (Sw(0x217c) != 0 || (Sw(0x2104) & 4) != 0 || Sw(0x2104) == 0 || GetFlag(0x4c7)) return;
  if (GetFlag(0xa2f) || (GetFlag(0xa28) && !GetFlag(0xa2d))) return;
  using namespace Impacto::Vm::Interface;
  if (PADcustom.size() <= 22) return;
  const bool over = FUN_00446ef0(6, 10, 0);
  if (over) *reinterpret_cast<uint8_t*>(Sg0Emu::At(0x02edac92)) = 1;
  const uint32_t mouse = MouseBits();
  if ((over && (mouse & 1)) || (mouse & 4)) {
    PADinputButtonWentDown |= PADcustom[22];
    ClearMouse();
  }
}

namespace {

// draw an engine background / character of the scene whatever its layer and display flag (the original draws the
// buffer itself, 0x436bf0 / 0x43a340)
template <typename T>
void DrawAnyLayer(T& obj) {
  const bool show = obj.Show;
  const auto layers = obj.Layers;
  obj.Show = true;
  obj.Layers = {-0x7fff, -0x7fff};
  obj.Render(-0x7fff);
  obj.Show = show;
  obj.Layers = layers;
}

// 0x4361e0: the Amadeus call: the background ScrWork 0x67c0 and the characters 0x67c4 / 0x67c8 (buffer + 1, 2..8)
// drawn into render target 6, which the phone shows (0x46c450)
void DrawAmadeus() {
  if (!FUN_0046b660()) return;
  const int b = Sw(0x67c0);
  const uint32_t bg = ((uint32_t)b - 2u < 7 && !GetFlag(b + 0x4f5)) ? (uint32_t)b - 1 : 0xff;
  auto chara = [](int v) -> uint32_t {
    const uint32_t i = (uint32_t)v - 1;
    return ((uint32_t)v - 2u > 6 || Sw((int)i * 0xa0 + 0x4fd4) == 0xffff) ? 0xff : i;
  };
  uint32_t c1 = chara(Sw(0x67c4)), c2 = chara(Sw(0x67c8));
  FUN_0044b5a0(6);
  FUN_00446e90(0);
  if (bg < 8) {
    Background2D* b2d = Backgrounds2D[ScrWork[Profile::ScriptVars::SW_BG1SURF + bg]];
    if (b2d && b2d->Status == LoadStatus::Loaded) DrawAnyLayer(*b2d);
  }
  auto drawChara = [](uint32_t c) {
    Character2D& ch = Characters2D[ScrWork[Profile::ScriptVars::SW_CHA1SURF + c]];
    if (ch.Status != LoadStatus::Loaded) return;
    ch.UpdateState((int)c);
    DrawAnyLayer(ch);
  };
  if (c1 < 8 && c2 < 8 && c1 != c2) {
    // the lower priority (ScrWork 0x4fd8 of the character) first
    if (Sw((int)c2 * 0xa0 + 0x4fd8) < Sw((int)c1 * 0xa0 + 0x4fd8)) std::swap(c1, c2);
    drawChara(c1);
    drawChara(c2);
  } else if (c1 < 8) {
    drawChara(c1);
  } else if (c2 < 8) {
    drawChara(c2);
  }
  FUN_0044b5a0(8);
}

}  // namespace

void RenderEarly() {
  FUN_004709d0();
  FUN_0046b870();
  DrawAmadeus();
}

namespace {

// 0x43f1b0: the phone on the layers ScrWork[6603] / ScrWork[6610]
void DrawOnLayer(int layer) {
  if (layer == Sw(0x672c)) {
    if (Sw(0x6810) == 0)
      FUN_0046bc00();
    else
      FUN_0046b9c0(0);
  }
  if (layer == Sw(0x6748)) {
    if (Sw(0x681c) == 0)
      FUN_0046bc00();
    else
      FUN_0046b9c0(1);
  }
}

// The message window is a layer of the original too (ScrWork[6011], 0x43f1b0 -> 0x441330); the engine draws it
// after all layers, so what the original draws above it comes after it here (RenderAfterText).
bool TextDrawn() {
  for (DrawComponentType c : Game::DrawComponents) {
    if (c == DrawComponentType::None) break;
    if (c == DrawComponentType::Text) return true;
  }
  return false;
}
bool AboveText(int layer) { return layer > Sw(0x5dec) && TextDrawn(); }

// 0x475860, after the layers: the phone mark of the message window
void DrawMark() {
  // DAT_02ee565c: the message window is hidden (0x489d40)
  *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x02ee565c)) = GetFlag(Profile::ScriptVars::SF_UIHIDDEN) ? 1 : 0;
  FUN_00475860();
}

}  // namespace

void RenderLayer(int layer) {
  if (!AboveText(layer)) DrawOnLayer(layer);
}

void RenderAfterText() {
  const int a = Sw(0x672c), b = Sw(0x6748);
  const int lo = std::min(a, b), hi = std::max(a, b);
  if (AboveText(lo)) DrawOnLayer(lo);
  if (hi != lo && AboveText(hi)) DrawOnLayer(hi);
  DrawMark();
}

void RenderMain() {
  static int ct = 0;
  if (DebugTools::Enabled() && ++ct % 15 == 0)  // for the porting tools (work scripts of the porting tools)
    ImpLog(LogLevel::Debug, LogChannel::General,
           "SG0 phone: 2608 {} 1611 {} 2600 {} alpha {} surf74 {} 6602 {} ab4 {} ab7 {} 6655 {:x} 6656 {} rine {:x} pri {} {} mes {} menu {} screen {} {} tipsf {}{} tl {} {} f457 {} scr {} bgm {} {} {} {} st {} dc {}\n",
           GetFlag(0xa30), GetFlag(1611), GetFlag(2600), *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x0198a360)),
           Renderer->SurfToId.contains(0x4a), Sw(0x6728), GetFlag(0xab4), GetFlag(0xab7), Sw(0x67fc), Sw(0x6800),
           *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x0198a2f8)), Sw(0x672c), Sw(0x6748), Sw(0x5dec), Sw(0x217c),
           Sw(0x2190), Sw(0x218c), GetFlag(2303), GetFlag(2312), *reinterpret_cast<int32_t*>(Sg0Emu::At(0x016dc440)),
           *reinterpret_cast<int32_t*>(Sg0Emu::At(0x016dc43c)), GetFlag(457), [] {
             for (const auto& m : Vm::LoadedScriptMetas)
               if (m.FileName.rfind("SG0_", 0) == 0) return m.FileName;
             return std::string("-");
           }(), *reinterpret_cast<int32_t*>(Sg0Emu::At(0x02ed16e0 + (*reinterpret_cast<uint32_t*>(Sg0Emu::At(0x00dde0ec)) & 1) * 0x98)),
           *reinterpret_cast<int32_t*>(Sg0Emu::At(0x02ed16ec + (*reinterpret_cast<uint32_t*>(Sg0Emu::At(0x00dde0ec)) & 1) * 0x98)),
           *reinterpret_cast<int32_t*>(Sg0Emu::At(0x02ed1718 + (*reinterpret_cast<uint32_t*>(Sg0Emu::At(0x00dde0ec)) & 1) * 0x98)),
           *reinterpret_cast<int32_t*>(Sg0Emu::At(0x02ed171c + (*reinterpret_cast<uint32_t*>(Sg0Emu::At(0x00dde0ec)) & 1) * 0x98)),
           (int)Audio::Channels[Audio::AC_BGM0]->GetState(), [] {
             std::string order;
             for (auto c : Game::DrawComponents) {
               if (c == DrawComponentType::None) break;
               order += std::to_string((int)c) + ",";
             }
             return order;
           }());
  if (!TextDrawn()) DrawMark();
}

// 0x475ea0 only: the tables of _phone (10:37 00, run once at start) stay
void Reset() { FUN_00475ea0(); }

void Save(uint8_t* data) {
  undefined4 size = 0;
  FUN_00475ed0(data, &size);
}

void Load(const uint8_t* data) {
  undefined4 size = 0;
  FUN_00470620(const_cast<uint8_t*>(data), &size);
}

}  // namespace Phone
}  // namespace SG0
}  // namespace Impacto
