// The Game.exe functions the translated STEINS;GATE 0 phone calls (phonecode.cpp), on the engine: sprites of the
// script loaded surfaces, render targets, the text routines of the phone (their own glyph widths and line breaking,
// drawn from the font sheet), hit areas, flags and input.
#include "phone.h"

#include <algorithm>
#include <vector>

#include "phoneglobals.h"
#include "../../audio/audiochannel.h"
#include "../../data/savesystem.h"
#include "../../games/mo6twpc/savesystem.h"
#include "../../audio/audiosystem.h"
#include "../../inputsystem.h"
#include "../../log.h"
#include "../../mem.h"
#include "../../profile/game.h"
#include "../../profile/sprites.h"
#include "../../renderer/renderer.h"
#include "../../spritesheet.h"
#include "../../background2d.h"
#include "../../vm/expression.h"
#include "../../vm/interface/input.h"
#include "../../vm/thread.h"
#include "../../vm/vm.h"

namespace Impacto {
namespace SG0 {

namespace Sg0Emu {

// 0x42fb00 on a script string: the expression at p (a colour tag), its value into *out; the position after it
const uint8_t* EvalAt(const uint8_t* p, void* out) {
  for (uint32_t b = 0; b < Vm::MaxLoadedScripts; b++) {
    const auto& buf = Vm::ScriptBuffers[b];
    if (buf.empty() || p < buf.data() || p >= buf.data() + buf.size()) continue;
    Vm::Sc3VmThread thread;
    thread.ScriptBufferId = b;
    thread.IpOffset = (uint32_t)(p - buf.data());
    const int v = Vm::ExpressionEval(&thread);
    if (out) std::memcpy(out, &v, 4);
    return buf.data() + thread.IpOffset;
  }
  if (out) std::memset(out, 0, 4);
  return p + 1;
}

const uint8_t* LabelPtr(uint32_t buffer, uint32_t label) {
  return Vm::ScriptBuffers[buffer].data() + Vm::ScriptGetLabelAddress(buffer, label);
}

const uint8_t* StrPtr(uint32_t buffer, uint32_t strNo) {
  return Vm::ScriptBuffers[buffer].data() + Vm::ScriptGetStrAddress(buffer, strNo);
}

}  // namespace Sg0Emu

namespace PhoneCode {

using namespace Impacto::Vm;

namespace {

constexpr float Scale = 1.5f;  // 1280x720 units of the text routines -> 1920x1080

// ------------------------------------------------------------------------------------------------ sprites

// The phone textures are loaded by the scripts (LoadTexture into surfaces 74, 170..179); the profile lists them as
// script handled sheets, so a surface is drawn from the sheet whose file the script put there.
const SpriteSheet* SurfaceSheet(int surf) {
  auto surfIt = Renderer->SurfToId.find(surf);
  if (surfIt == Renderer->SurfToId.end()) {
    // a file the engine keeps loaded itself (not a script handled sheet, e.g. DATA01 in surface 80): the script's
    // load named it
    auto loaderIt = SpriteLoader::Sprites.find(surf);
    if (loaderIt != SpriteLoader::Sprites.end() && loaderIt->second->ArchiveId >= 0) {
      const Io::AssetPath want = Io::AssetPathKey::KeyToAssetPath(
          {.MountId = (uint32_t)loaderIt->second->ArchiveId, .Id = (uint32_t)loaderIt->second->FileId});
      for (auto const& [name, sheet] : Profile::SpriteSheets)
        if (!sheet.ScriptHandled && sheet.Path.Mount == want.Mount && sheet.Path.Id == want.Id) return &sheet;
    }
    static bool empty[256] = {};
    if (surf >= 0 && surf < 256 && !empty[surf]) {
      empty[surf] = true;
      ImpLog(LogLevel::Warning, LogChannel::General, "SG0 phone: surface {} has nothing loaded\n", surf);
    }
    return nullptr;
  }
  auto keyIt = Renderer->SheetPathToId.find(Io::AssetPathKey::KeyToAssetPath(surfIt->second));
  if (keyIt == Renderer->SheetPathToId.end()) return nullptr;
  for (auto const& [name, sheet] : Profile::SpriteSheets) {
    if (!sheet.ScriptHandled) continue;
    auto idIt = Renderer->SheetPathToId.find(sheet.Path);
    if (idIt != Renderer->SheetPathToId.end() && keyIt->second == idIt->second) return &sheet;
  }
  static bool logged[256] = {};
  if (surf >= 0 && surf < 256 && !logged[surf]) {
    logged[surf] = true;
    ImpLog(LogLevel::Warning, LogChannel::General, "SG0 phone: surface {} has {}/{} (no script handled sheet)\n", surf,
           Io::AssetPathKey::KeyToAssetPath(surfIt->second).Mount, surfIt->second.Id);
  }
  return nullptr;
}

// render target n of the original is drawable as surface 200 + n; target 8 is the screen
int CurrentTarget = 8;
int Framebuffer(int target) { return target == 8 ? 0 : target; }

// a sprite of the part (sx, sy, w, h) of surface `slot`, false if the surface has nothing loaded
Sprite ScreenCap;  // render target 8 (the screen) as far as drawn, taken by CaptureScreen

// a surface's sheet, also a picture the script loaded with LoadPic from the bg archive (the CG library's CG): an
// engine background buffer
const SpriteSheet* AnySheet(int slot) {
  if (!Renderer->SurfToId.contains(slot)) {
    auto bgIt = Backgrounds2D.find(slot);
    if (bgIt != Backgrounds2D.end() && bgIt->second && bgIt->second->Status == LoadStatus::Loaded)
      return &bgIt->second->BgSprite.Sheet;
  }
  return SurfaceSheet(slot);
}

bool SurfaceSprite(int slot, float sx, float sy, float w, float h, Sprite& out, SpriteSheet& fbSheet) {
  if (slot == 208) {
    if (ScreenCap.Sheet.Texture == 0) return false;
    out = ScreenCap;
    const glm::vec2 k = glm::vec2(ScreenCap.Sheet.DesignWidth, ScreenCap.Sheet.DesignHeight) /
                        glm::vec2(Profile::Game::DesignWidth, Profile::Game::DesignHeight);
    out.Bounds = RectF(sx * k.x, sy * k.y, w * k.x, h * k.y);
    return true;
  }
  if (slot >= 0xd2 && slot < 0xd2 + 2 * SaveSystem::MaxSaveEntries) {  // save thumbnails: full, then quick saves
    const int i = slot - 0xd2;
    out = SaveSystem::GetSaveThumbnail(i < SaveSystem::MaxSaveEntries ? SaveSystem::SaveType::Full
                                                                       : SaveSystem::SaveType::Quick,
                                       i % SaveSystem::MaxSaveEntries);
    if (w != 0 && h != 0) out.Bounds = RectF(sx, sy, w, h);
    return out.Sheet.Texture != 0;
  }
  if (slot >= 200 && slot < 200 + MaxFramebuffers && slot != 208) {
    const RectF viewport = Window->GetViewport();
    fbSheet = SpriteSheet(viewport.Width, viewport.Height);
    fbSheet.IsScreenCap = true;
    fbSheet.Texture = Renderer->GetFramebufferTexture(slot - 200);
    const glm::vec2 k = viewport.GetSize() / glm::vec2(Profile::Game::DesignWidth, Profile::Game::DesignHeight);
    out = Sprite(fbSheet, sx * k.x, sy * k.y, w * k.x, h * k.y, 1.0f / k);
    return true;
  }
  const SpriteSheet* sheet = AnySheet(slot);
  if (!sheet) return false;
  out = Sprite(*sheet, sx, sy, w, h);
  return true;
}

glm::vec4 Tint(uint32_t rgb, int alpha) {
  return glm::vec4(((rgb >> 16) & 0xff) / 255.0f, ((rgb >> 8) & 0xff) / 255.0f, (rgb & 0xff) / 255.0f,
                   std::clamp(alpha / 255.0f, 0.0f, 1.0f));
}

// ------------------------------------------------------------------------------------------------ text

const uint8_t* Rd(uint32_t address) { return Sg0Emu::At(address); }

// A script string: handle of FUN_0047f1f0, or text in memory (a buffer the original's code filled: Base)
struct Str {
  uint32_t Buffer = 0;
  uint32_t Offset = 0;
  const uint8_t* Base = nullptr;
  const uint8_t* P() const { return (Base ? Base : ScriptBuffers[Buffer].data()) + Offset; }
};

Str StrOf(const Arg& a) {
  Str s;
  if (a.K == Arg::Ptr) {
    s.Base = a.P<const uint8_t>();
    return s;
  }
  const uint32_t h = a.U();
  if (!(h & 0x80000000u)) {
    ImpLog(LogLevel::Error, LogChannel::General, "SG0 phone: not a string handle {:08x}\n", h);
    return s;
  }
  s.Buffer = (h >> 26) & 0x1f;
  s.Offset = h & 0x3ffffff;
  return s;
}

// 0x42fb00 on a colour tag (0x04 + expression): evaluates it, moves the string position past it
int TagValue(Str& s) {
  if (s.Base) {  // text in memory: Sg0Emu::EvalAt finds the script buffer it is in (or skips the tag byte)
    int v = 0;
    s.Offset = (uint32_t)(Sg0Emu::EvalAt(s.P(), &v) - s.Base);
    return v;
  }
  Sc3VmThread thread;
  thread.ScriptBufferId = s.Buffer;
  thread.IpOffset = s.Offset + 1;
  const int v = ExpressionEval(&thread);
  s.Offset = thread.IpOffset;
  return v;
}

bool StartsWord(uint32_t code) {  // glyphs that stay on the line of the word before them (0x5cb108 and the marks)
  if ((code != 0 && code <= 0x3e) || code == 0x4a) return true;
  for (int i = 0; i < 10; i++)
    if (*reinterpret_cast<const uint32_t*>(Rd(0x5cb108 + i * 4)) == code) return true;
  return false;
}

// width of a glyph as the draw routines take it: `table` 0x5cb250 / 0x5c9b58; cell = width of its cell (of 32)
uint32_t DrawWidth(uint32_t code, uint32_t size, uint32_t table, uint32_t& cell) {
  if (code < 0x15f) {
    cell = Rd(table)[code];
    return cell * size >> 5;
  }
  if (code < 0x1ec0) {
    cell = 0x20;
    return size;
  }
  cell = Rd(0x5c9b59)[0];
  return cell * size >> 5;
}

// width of a glyph as the measuring routines 0x45d840 / 0x45d9d0 take it
uint32_t MeasureWidth(uint32_t code, uint32_t size) {
  if (code < 0x15f) return Rd(0x5cb250)[code] * size >> 5;
  if (code < 0x1ec0) return size;
  return Rd(0x5c9b59)[0];
}

uint32_t TagColor(int index, bool shadow) {  // 0x5cb3e0: pairs of (colour, shadow colour)
  return *reinterpret_cast<const uint32_t*>(Rd(0x5cb3e0 + index * 8 + (shadow ? 4 : 0)));
}

struct PlacedGlyph {
  uint32_t Code, Cell;
  float X0, X1, Y;
  uint32_t Color;
};

// glyph cell (code % 64, code / 64) of 32 units, drawn stretched over (x0, y)..(x1, y + size) (0x448fc0)
// the font of surface `font` (76 font_a, 78 font2_a as the scripts load them), else the profile's font sheet
const SpriteSheet* FontSheet(int font) {
  if (const SpriteSheet* sheet = SurfaceSheet(font)) return sheet;
  auto sheetIt = Profile::SpriteSheets.find("Font");
  return sheetIt == Profile::SpriteSheets.end() ? nullptr : &sheetIt->second;
}

void DrawGlyphs(int font, const std::vector<PlacedGlyph>& glyphs, uint32_t size, int alpha) {
  const SpriteSheet* sheet = FontSheet(font);
  if (!sheet || alpha <= 0) return;
  for (const PlacedGlyph& g : glyphs) {
    const uint32_t col = g.Code & 0x3f, row = g.Code >> 6;
    Sprite sprite(*sheet, (col * 0x20 + 1) * Scale, (row * 0x20 + 1) * Scale,
                  ((int)g.Cell - 2) * Scale, 45.0f);
    Renderer->DrawSprite(sprite, RectF(g.X0 * Scale, g.Y * Scale, (g.X1 - g.X0) * Scale, size * Scale),
                         Tint(g.Color, alpha));
  }
}

}  // namespace

// ------------------------------------------------------------------------------------------------ input

namespace {
struct HitArea {
  int Group, Index;
  RectF Area;
};
std::vector<HitArea> Areas;  // registered since the last frame start
std::vector<HitArea> Hovered;
uint32_t FrameMouse = 0;
int32_t FrameWheel = 0;
}  // namespace

// The input system of the original (0x4b1210 / 0x4b17a0): the areas registered during a frame decide what the mouse
// is over at the start of the next one.
void BeginFrame() {
  Hovered.clear();
  // the mouse (or the finger) points at nothing once a key or the pad was used last: the keyboard cursor of a
  // list is not taken back by where the pointer was left
  const bool pointer = Input::CurrentInputDevice == Input::Device::Mouse ||
                       Input::CurrentInputDevice == Input::Device::Touch;
  for (const HitArea& a : Areas)
    if (pointer && a.Area.ContainsPoint(Input::CurMousePos)) Hovered.push_back(a);
  Areas.clear();
}

// CaptureScreencap copies into the sprite's texture but only makes one when the size changes (and it sets the size
// first), so the texture is made here.
void CaptureScreen() {
  const RectF viewport = Window->GetViewport();
  if (ScreenCap.Sheet.Texture == 0 || ScreenCap.Sheet.DesignWidth != viewport.Width ||
      ScreenCap.Sheet.DesignHeight != viewport.Height) {
    if (ScreenCap.Sheet.Texture != 0) Renderer->FreeTexture(ScreenCap.Sheet.Texture);
    std::vector<uint8_t> black((size_t)viewport.Width * (size_t)viewport.Height * 4, 0);
    ScreenCap.Sheet.Texture = Renderer->SubmitTexture(TexFmt_RGBA, black.data(), (int)viewport.Width,
                                                       (int)viewport.Height);
  }
  Renderer->CaptureScreencap(ScreenCap);
}

void BridgeInput() {
  using namespace Impacto::Vm::Interface;
  *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x01979f10)) = PADinputButtonWentDown;
  *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x01979f14)) = PADinputButtonIsDown;
  *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x01979f18)) = PADinputButtonRepeatDown;
  *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x01979f1c)) = PADinputButtonRepeatAccelDown;
  // the configurable buttons (PADcustom) of the original at 0x197a1c0
  for (size_t i = 0; i < PADcustom.size() && i < 64; i++)
    *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x0197a1c0 + (uint32_t)i * 4)) = PADcustom[i];
  *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x032fc7a0)) = FrameMouse;
  *reinterpret_cast<int32_t*>(Sg0Emu::At(0x032fc7e0)) = FrameWheel;
  // buttons held (1 left, 2 right; a finger on the screen is the left button) and the position (screen pixels)
  *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x032fc7a8)) =
      (Input::MouseButtonIsDown[SDL_BUTTON_LEFT] || Input::TouchHeldDown ? 1u : 0u) |
      (Input::MouseButtonIsDown[SDL_BUTTON_RIGHT] ? 2u : 0u);
  *reinterpret_cast<int32_t*>(Sg0Emu::At(0x032fc7ec)) = (int32_t)Input::CurMousePos.x;
  *reinterpret_cast<int32_t*>(Sg0Emu::At(0x032fc7f0)) = (int32_t)Input::CurMousePos.y;
  // the mouse moved since the left button went down (0x32fc804 / 0x32fc808)
  static glm::vec2 down = Input::CurMousePos;
  if (FrameMouse & 1) down = Input::CurMousePos;
  *reinterpret_cast<int32_t*>(Sg0Emu::At(0x032fc804)) = (int32_t)(Input::CurMousePos.x - down.x);
  *reinterpret_cast<int32_t*>(Sg0Emu::At(0x032fc808)) = (int32_t)(Input::CurMousePos.y - down.y);
  // 0x2efc1ec: window pixels per design pixel (the original works in window pixels; here in design pixels)
  *reinterpret_cast<float*>(Sg0Emu::At(0x02efc1ec)) = 1.0f;
}

// The mouse of this frame, taken before the scripts run (UpdateInput): while the phone is open the scene does not
// get it; the phone's update reads it once.
void CaptureInput() {
  FrameMouse = MouseBits();
  FrameWheel = Input::MouseWheelDeltaY > 0 ? 1 : Input::MouseWheelDeltaY < 0 ? -1 : 0;
}

// The mouse buttons that went down this frame as the original has them (1 left, 2 right, 4 middle); a tap is a left
// click, a two finger tap a right click.
uint32_t MouseBits() {
  uint32_t mouse = 0;
  if (Input::MouseButtonWentDown[SDL_BUTTON_LEFT] || Input::TouchTapCount == 1) mouse |= 1;
  if (Input::MouseButtonWentDown[SDL_BUTTON_RIGHT] || Input::TouchTapCount == 2) mouse |= 2;
  if (Input::MouseButtonWentDown[SDL_BUTTON_MIDDLE]) mouse |= 4;
  return mouse;
}

// The phone's clicks do not reach the scene.
void ClearMouse() {
  for (bool& b : Input::MouseButtonWentDown) b = false;
  Input::TouchTapCount = 0;
  Impacto::Vm::Interface::PADinputMouseWentDown = 0;
}

// After the phone's update: the buttons it took (it clears them in its copy) are gone for the scripts too, and
// the scene gets no clicks while the phone is open.
void ConsumeInput() {
  using namespace Impacto::Vm::Interface;
  PADinputButtonWentDown &= *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x01979f10));
  ClearMouse();
  FrameMouse = 0;
  FrameWheel = 0;
  LoopFrames = 2;
}

// The ringtone list plays the ringtone through the BGM channel request of the original (0x2ed16e0 + channel * 0x98:
// track, loop, ..., play request; channel DAT_00dde0f0, the BGM channel not playing) and stops it with track -1.
// Here the ringtone plays on the second BGM channel while the scene's BGM waits.
void BridgeAudio() {
  const uint32_t channel = *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x00dde0f0)) & 1;
  int32_t* req = reinterpret_cast<int32_t*>(Sg0Emu::At(0x02ed16e0 + channel * 0x98));
  static int32_t playing = -1;
  if (req[0] >= 0 && req[3] != 0) {
    if (req[0] != playing) {
      Audio::Channels[Audio::AC_BGM0]->Pause();
      Audio::Channels[Audio::AC_BGM1]->Play("bgm", req[0], req[1] != 0, 0.0f);
      playing = req[0];
    }
    req[3] = 0;
  } else if (req[0] == -1 && playing != -1) {
    Audio::Channels[Audio::AC_BGM1]->Stop(0.0f);
    Audio::Channels[Audio::AC_BGM0]->Resume();
    playing = -1;
  }
}

bool FUN_00446ef0(Arg group, Arg index, Arg) {
  for (const HitArea& a : Hovered)
    if (a.Group == group.I() && a.Index == index.I()) return true;
  return false;
}

void FUN_00446f60(Arg x, Arg y, Arg w, Arg h, Arg group, Arg index) {
  if (Areas.size() < 4096) Areas.push_back({group.I(), index.I(), RectF(x.Fl(), y.Fl(), w.Fl(), h.Fl())});
}

char FUN_0046b010(Arg key) {  // a key of the keyboard configuration went down; it is taken
  bool down = false;
  Impacto::Vm::Interface::ForEachKbCustom(key.I(), [&](Input::KeyboardScanCode code) {
    if (Input::KeyboardButtonWentDown[code]) {
      down = true;
      Input::KeyboardButtonWentDown[code] = false;
    }
  });
  return down;
}

// 0x46b320 / 0x46b4a0: the button masks of the original's keyboard / pad layouts (only the input module uses them,
// the phone reads the engine's PADcustom through BridgeInput)
void FUN_0046b320() {}
void FUN_0046b4a0() {}
void FUN_004c65a0(Arg, Arg) {}

// ------------------------------------------------------------------------------------------------ drawing

void FUN_0044b5a0(Arg target) {
  CurrentTarget = target.I();
  Renderer->SetFramebuffer(Framebuffer(CurrentTarget));
}

void FUN_00446e90(Arg) {  // 0x4c1210: clear the render target (to transparent: what is not drawn over stays unseen)
  Renderer->ClearFramebuffer(Framebuffer(CurrentTarget), glm::vec4(0.0f));
}

void FUN_0044cba0(Arg slot, Arg sx, Arg sy, Arg w, Arg h, Arg dx, Arg dy, Arg color, Arg alpha, Arg) {
  if (alpha.I() <= 0) return;
  Sprite sprite;
  SpriteSheet fb;
  if (!SurfaceSprite(slot.I(), sx.Fl(), sy.Fl(), w.Fl(), h.Fl(), sprite, fb)) return;
  Renderer->DrawSprite(sprite, RectF(dx.Fl(), dy.Fl(), w.Fl(), h.Fl()), Tint(color.U(), alpha.I()));
}

void FUN_0044f270(Arg slot, Arg sx, Arg sy, Arg w, Arg h, Arg x0, Arg y0, Arg x1, Arg y1, Arg color, Arg alpha,
                  Arg) {
  if (alpha.I() <= 0) return;
  Sprite sprite;
  SpriteSheet fb;
  if (!SurfaceSprite(slot.I(), sx.Fl(), sy.Fl(), w.Fl(), h.Fl(), sprite, fb)) return;
  Renderer->DrawSprite(sprite, RectF(x0.Fl(), y0.Fl(), x1.Fl() - x0.Fl(), y1.Fl() - y0.Fl()),
                       Tint(color.U(), alpha.I()));
}

void FUN_00448d40(Arg x, Arg y, Arg w, Arg h, Arg color, Arg alpha, Arg) {
  if (alpha.I() <= 0) return;
  Renderer->DrawQuad(RectF(x.Fl(), y.Fl(), w.Fl(), h.Fl()), Tint(color.U(), alpha.I()));
}

void FUN_0044c0b0(Arg slot, Arg maskSlot, Arg sx, Arg sy, Arg w, Arg h, Arg mx, Arg my, Arg dx, Arg dy, Arg color,
                  Arg alpha, Arg, Arg progress, Arg range) {
  Sprite sprite, mask;
  SpriteSheet fb, fbMask;
  if (!SurfaceSprite(slot.I(), sx.Fl(), sy.Fl(), w.Fl(), h.Fl(), sprite, fb)) return;
  if (!SurfaceSprite(maskSlot.I(), mx.Fl(), my.Fl(), w.Fl(), h.Fl(), mask, fbMask)) return;
  const int fade = range.I() != 0 ? range.I() : 0x10;
  const int p = std::clamp(progress.I(), 0, fade + 0x100);
  const RectF dest(dx.Fl(), dy.Fl(), w.Fl(), h.Fl());
  const glm::vec4 tint = Tint(color.U(), alpha.I());
  Renderer->DrawMaskedSprite(sprite, mask, dest, dest, p, fade, glm::mat4(1.0f), glm::mat4(1.0f),
                             std::array<glm::vec4, 4>{tint, tint, tint, tint});
}

// 0x4bdb60: `triangles` * 3 vertices of 10 floats: x, y (screen), z, rhw, r, g, b, a, u, v
void FUN_004489f0(Arg slot, Arg vertices, Arg triangles, Arg) {
  const SpriteSheet* sheet = SurfaceSheet(slot.I());
  if (!sheet) return;
  const float* v = vertices.P<const float>();
  const int count = triangles.I() * 3;
  std::vector<VertexBufferSprites> verts(count);
  std::vector<uint16_t> indices(count);
  for (int i = 0; i < count; i++, v += 10) {
    verts[i].Position = glm::vec2(v[0], v[1]);
    verts[i].Tint = glm::vec4(v[4], v[5], v[6], v[7]);
    verts[i].UV = glm::vec2(v[8], v[9]);
    indices[i] = (uint16_t)i;
  }
  Renderer->DrawPrimitives(*sheet, ShaderProgramType::Sprite, verts, indices);
}

// ------------------------------------------------------------------------------------------------ text

// 0x462f30: one line of at most maxGlyphs glyphs; squeezed to maxWidth when wider
void FUN_00462f30(Arg font, Arg x, Arg y, Arg maxWidth, Arg str, Arg maxGlyphs, Arg color, Arg size, Arg alpha) {
  Str s = StrOf(str);
  const uint32_t limit = maxGlyphs.U() ? maxGlyphs.U() : 0xff;
  const uint32_t maxW = maxWidth.U() ? maxWidth.U() : 0x500;
  const uint32_t sz = size.U();
  const uint32_t table = font.I() == 0x4c ? 0x5c9b58 : 0x5cb250;
  const bool shadow = color.U() == 0;
  uint32_t col = color.U();
  struct G {
    uint32_t Code, Cell, W, Color;
  };
  std::vector<G> gs;
  uint32_t total = 0;
  for (const uint8_t* p = s.P(); *p != 0xff && gs.size() <= limit; p = s.P()) {
    if (*p & 0x80) {
      const uint32_t code = ((*p & 0x7f) << 8) | p[1];
      uint32_t cell;
      const uint32_t w = DrawWidth(code, sz, table, cell);
      total += w;
      gs.push_back({code, cell, w, col});
      s.Offset += 2;
    } else if (*p == 0) {
      total = 0;
      s.Offset++;
    } else if (*p == 4) {
      col = TagColor(TagValue(s), shadow);
    } else {
      s.Offset++;
    }
  }
  if (maxW < total)
    for (G& g : gs) g.W = g.W * maxW / total;
  std::vector<PlacedGlyph> placed;
  int gx = x.I();
  for (const G& g : gs) {
    placed.push_back({g.Code, g.Cell, (float)gx, (float)(gx + (int)g.W), (float)y.I(), g.Color});
    gx += g.W;
  }
  DrawGlyphs(font.I(), placed, sz, alpha.I());
}

// 0x461220: lines `skipLines` .. `skipLines + lines` of a text broken at maxWidth
void FUN_00461220(Arg font, Arg x, Arg y, Arg maxWidth, Arg str, Arg skipLines, Arg lines, Arg color, Arg size,
                  Arg alpha, Arg draw) {
  Str s = StrOf(str);
  const uint32_t maxW = maxWidth.U() ? maxWidth.U() : 0x500;
  const uint32_t sz = size.U();
  const uint32_t table = font.I() == 0x4e ? 0x5cb250 : 0x5c9b58;
  // the lines skipped: broken at the width, no keeping of words
  uint32_t line = 0, w = 0;
  for (const uint8_t* p = s.P(); line < skipLines.U(); p = s.P()) {
    if (*p == 0xff) return;
    if (*p & 0x80) {
      uint32_t cell;
      w += DrawWidth(((*p & 0x7f) << 8) | p[1], sz, table, cell);
      if (maxW < w) {
        line++;
        w = 0;
      } else {
        s.Offset += 2;
      }
    } else if (*p == 0) {
      line++;
      w = 0;
      s.Offset++;
    } else if (*p == 4) {
      TagValue(s);
    } else {
      s.Offset++;
    }
  }
  const bool shadow = color.U() == 0;
  uint32_t col = color.U();
  line = 0;
  w = 0;
  int gx = x.I();
  std::vector<PlacedGlyph> placed;
  bool inWord = false;
  size_t wordGlyph = 0;
  Str wordStart;
  uint32_t wordX = 0;
  for (const uint8_t* p = s.P(); line < lines.U() && *p != 0xff; p = s.P()) {
    if (*p & 0x80) {
      const uint32_t code = ((*p & 0x7f) << 8) | p[1];
      if (w == 0 && code == 0x3f) {  // a space at the start of a line
        s.Offset += 2;
        continue;
      }
      if (StartsWord(code)) {
        if (!inWord) {
          wordGlyph = placed.size();
          wordStart = s;
          wordX = w;
        }
        inWord = true;
      } else {
        inWord = false;
      }
      uint32_t cell;
      const uint32_t gw = DrawWidth(code, sz, table, cell);
      w += gw;
      if (maxW < w) {
        if (inWord && wordX != 0) {  // the marks go to the next line with the glyph before them
          placed.resize(wordGlyph);
          s = wordStart;
        }
        line++;
        w = 0;
        gx = x.I();
        inWord = false;
        continue;
      }
      s.Offset += 2;
      placed.push_back({code, cell, (float)gx, (float)(gx + (int)gw), (float)(line * sz + y.I()), col});
      gx += gw;
    } else {
      if (*p == 0) {
        line++;
        w = 0;
        gx = x.I();
        s.Offset++;
      } else if (*p == 4) {
        col = TagColor(TagValue(s), shadow);
      } else {
        s.Offset++;
      }
      inWord = false;
    }
  }
  if (draw.I() != 0) DrawGlyphs(font.I(), placed, sz, alpha.I());
}

namespace {
// 0x45d840 / 0x45d9d0: lines of a text broken at maxWidth, the width of its last line
int Measure(uint32_t maxWidth, Str s, uint32_t size, uint32_t* lastWidth) {
  if (maxWidth == 0) maxWidth = 0x500;
  int lines = 1;
  uint32_t w = 0, prevW = 0;
  bool wrapped = false, inWord = false;
  Str wordStart;
  uint32_t wordX = 0;
  for (const uint8_t* p = s.P(); *p != 0xff; p = s.P()) {
    if (*p & 0x80) {
      const uint32_t code = ((*p & 0x7f) << 8) | p[1];
      if (w == 0 && code == 0x3f) {
        s.Offset += 2;
        continue;
      }
      if (StartsWord(code)) {
        if (!inWord) {
          wordStart = s;
          wordX = w;
        }
        inWord = true;
      } else {
        inWord = false;
      }
      const uint32_t nw = w + MeasureWidth(code, size);
      if (maxWidth < nw) {
        if (inWord && wordX != 0) s = wordStart;
        prevW = w;
        lines++;
        w = 0;
        wrapped = true;
        inWord = false;
        continue;
      }
      w = nw;
      s.Offset += 2;
      wrapped = false;
    } else {
      if (*p == 0) {
        prevW = w;
        lines++;
        w = 0;
        wrapped = false;
        s.Offset++;
      } else if (*p == 4) {
        TagValue(s);
      } else {
        s.Offset++;
      }
      inWord = false;
    }
  }
  if (w == 0 && wrapped) {  // broken right at the end: the last line is the one before
    lines--;
    if (lastWidth) *lastWidth = prevW;
  } else if (lastWidth) {
    *lastWidth = w;
  }
  return lines;
}
}  // namespace

int FUN_0045d840(Arg maxWidth, Arg str, Arg size) { return Measure(maxWidth.U(), StrOf(str), size.U(), nullptr); }

int FUN_0045d9d0(Arg width, Arg str, Arg size) {
  uint32_t* w = width.P<uint32_t>();
  return Measure(w ? *w : 0, StrOf(str), size.U(), w);
}

int FUN_004643a0(Arg str, Arg maxGlyphs, Arg size) {
  Str s = StrOf(str);
  const uint32_t limit = maxGlyphs.U() ? maxGlyphs.U() : 0xff;
  const uint32_t sz = size.U();
  uint32_t w = 0, n = 0;
  for (const uint8_t* p = s.P(); *p != 0xff && n <= limit; p = s.P()) {
    if (*p & 0x80) {
      const uint32_t code = ((*p & 0x7f) << 8) | p[1];
      if (code < 0x15f)
        w += Rd(0x5cb250)[code] * sz >> 5;
      else if (code >= 0x1ec0)
        w += Rd(0x5cb251)[0] * sz >> 5;
      else
        w += sz;
      n++;
      s.Offset += 2;
    } else if (*p == 4) {
      TagValue(s);
    } else {
      s.Offset++;
    }
  }
  return (int)w;
}

// 0x4644a0: 0x4643a0 with the table 0x5c9b58 (the callers pass size 0x1a)
int FUN_004644a0(Arg str, Arg maxGlyphs, Arg size) {
  Str s = StrOf(str);
  const uint32_t limit = maxGlyphs.U() ? maxGlyphs.U() : 0xff;
  const uint32_t sz = size.U();
  uint32_t w = 0, n = 0;
  for (const uint8_t* p = s.P(); *p != 0xff && n <= limit; p = s.P()) {
    if (*p & 0x80) {
      const uint32_t code = ((*p & 0x7f) << 8) | p[1];
      if (code < 0x15f)
        w += Rd(0x5c9b58)[code] * sz >> 5;
      else if (code >= 0x1ec0)
        w += Rd(0x5c9b59)[0] * sz >> 5;
      else
        w += sz;
      n++;
      s.Offset += 2;
    } else if (*p == 4) {
      TagValue(s);
    } else {
      s.Offset++;
    }
  }
  return (int)w;
}

// 0x448fc0: a glyph cell (sx, sy, sw, sh in texture pixels) of font surface `font` stretched over (x0, y0)..(x1, y1)
void FUN_00448fc0(Arg font, Arg sx, Arg sy, Arg sw, Arg sh, Arg x0, Arg y0, Arg x1, Arg y1, Arg color, Arg alpha) {
  const SpriteSheet* sheet = FontSheet(font.I());
  if (!sheet || alpha.I() <= 0) return;
  Sprite sprite(*sheet, sx.Fl(), sy.Fl(), sw.Fl(), sh.Fl());
  Renderer->DrawSprite(sprite, RectF(x0.Fl(), y0.Fl(), x1.Fl() - x0.Fl(), y1.Fl() - y0.Fl()),
                       Tint(color.U(), alpha.I()));
}

// 0x44dd00: part (sx, sy, w, h) of a surface centred on (dx + w / 2, dy + h / 2), scaled by scale / 256 and turned
// by angle (65536 = a full turn)
// 0x449180: a glyph cell of font surface `font` (the next surface for the lower half of the font) stretched over
// (x0, y0)..(x1, y1), times the alpha of surface `maskSlot` at (mx, y0 + my) (the TIPS text fading at the edges)
void FUN_00449180(Arg font, Arg maskSlot, Arg sx, Arg sy, Arg sw, Arg sh, Arg x0, Arg y0, Arg x1, Arg y1, Arg mx,
                  Arg my, Arg mw, Arg, Arg color, Arg alpha) {
  if (alpha.I() <= 0) return;
  int slot = font.I();
  float fy = sy.Fl();
  if (fy > *reinterpret_cast<const float*>(Sg0Emu::At(0x0054a4bc))) {
    fy -= *reinterpret_cast<const float*>(Sg0Emu::At(0x0054a4bc));
    slot++;
  }
  const SpriteSheet* sheet = FontSheet(slot);
  if (!sheet) return;
  Sprite glyph(*sheet, sx.Fl(), fy, sw.Fl(), sh.Fl());
  const RectF dest(x0.Fl(), y0.Fl(), x1.Fl() - x0.Fl(), y1.Fl() - y0.Fl());
  Sprite mask;
  SpriteSheet fb;
  if (!SurfaceSprite(maskSlot.I(), mx.Fl(), y0.Fl() + my.Fl(), mw.Fl(), dest.Height, mask, fb)) {
    Renderer->DrawSprite(glyph, dest, Tint(color.U(), alpha.I()));
    return;
  }
  const glm::vec4 tint = Tint(color.U(), alpha.I());
  Renderer->DrawMaskedSpriteOverlay(glyph, mask, dest, dest, 256, 256, glm::mat4(1.0f), glm::mat4(1.0f), tint, false,
                                    true);
}

// 0x44cee0: part (sx, sy, w, h) of surface `slot` at (dx, dy), times the alpha of surface `maskSlot` (mx, my, mw, mh)
void FUN_0044cee0(Arg slot, Arg maskSlot, Arg sx, Arg sy, Arg w, Arg h, Arg mx, Arg my, Arg mw, Arg mh, Arg dx,
                  Arg dy, Arg color, Arg alpha, Arg) {
  if (alpha.I() <= 0) return;
  Sprite sprite, mask;
  SpriteSheet fb, fbMask;
  if (!SurfaceSprite(slot.I(), sx.Fl(), sy.Fl(), w.Fl(), h.Fl(), sprite, fb)) return;
  const RectF dest(dx.Fl(), dy.Fl(), w.Fl(), h.Fl());
  const glm::vec4 tint = Tint(color.U(), alpha.I());
  if (!SurfaceSprite(maskSlot.I(), mx.Fl(), my.Fl(), mw.Fl(), mh.Fl(), mask, fbMask)) {
    Renderer->DrawSprite(sprite, dest, tint);
    return;
  }
  Renderer->DrawMaskedSpriteOverlay(sprite, mask, dest, dest, 256, 256, glm::mat4(1.0f), glm::mat4(1.0f), tint, false,
                                    true);
}

void FUN_0044dd00(Arg slot, Arg sx, Arg sy, Arg w, Arg h, Arg dx, Arg dy, Arg color, Arg alpha, Arg, Arg angle,
                  Arg scale) {
  if (alpha.I() <= 0) return;
  Sprite sprite;
  SpriteSheet fb;
  if (!SurfaceSprite(slot.I(), sx.Fl(), sy.Fl(), w.Fl(), h.Fl(), sprite, fb)) return;
  const float k = scale.I() / 256.0f;
  const glm::vec2 centre(w.Fl() * 0.5f + dx.Fl(), h.Fl() * 0.5f + dy.Fl());
  glm::mat4 m = glm::translate(glm::mat4(1.0f), glm::vec3(centre, 0.0f));
  m = glm::rotate(m, angle.I() * 6.2831855f / 65536.0f, glm::vec3(0.0f, 0.0f, 1.0f));
  Renderer->DrawSprite(sprite, RectF(-w.Fl() * k * 0.5f, -h.Fl() * k * 0.5f, w.Fl() * k, h.Fl() * k), m,
                       Tint(color.U(), alpha.I()));
}

// ------------------------------------------------------------------------------------------------ script, misc

uint32_t FUN_0047f170(Arg buffer, Arg label, Arg, Arg) { return ScriptGetLabelAddress(buffer.U(), label.U()); }

}  // namespace PhoneCode
const uint8_t* Sg0Emu::HandlePtr(uint32_t handle) {
  using namespace PhoneCode;
  return StrOf(Arg(handle)).P();
}
namespace PhoneCode {

int FUN_00449780(Arg surface) {
  const SpriteSheet* sheet = AnySheet(surface.I());
  return sheet ? (int)sheet->DesignWidth : 0;
}
int FUN_004497e0(Arg surface) {
  const SpriteSheet* sheet = AnySheet(surface.I());
  return sheet ? (int)sheet->DesignHeight : 0;
}

uint8_t* EvBytes() {
  static uint8_t none[1200];
  auto* save = dynamic_cast<MO6TWPC::SaveSystem*>(SaveSystem::Implementation);
  return save ? save->EvBytes() : none;
}

uint8_t* BgmBytes() {
  static uint8_t none[200];
  auto* save = dynamic_cast<MO6TWPC::SaveSystem*>(SaveSystem::Implementation);
  return save ? save->BgmBytes() : none;
}

uint8_t* TipsBits() {
  static uint8_t none[0x400];
  auto* save = dynamic_cast<MO6TWPC::SaveSystem*>(SaveSystem::Implementation);
  return save ? save->TipsBits() : none;
}

// the handle: 0x80000000 | buffer << 26 | the offset of the text in the buffer (handle + n is n bytes on, like the
// address of the original)
uint32_t FUN_0047f1f0(Arg buffer, Arg str) {
  return 0x80000000u | (buffer.U() & 0x1f) << 26 | (ScriptGetStrAddress(buffer.U(), str.U()) & 0x3ffffff);
}

int FUN_00490e60() { return Phone::Language; }

int FUN_004919d0(Arg flag, Arg) { return GetFlag(flag.U()) ? 1 : 0; }

void FUN_00491b90(Arg flag, Arg value) { SetFlag(flag.U(), value.U() != 0); }

void FUN_004d3170(Arg dst, Arg src, Arg n) { std::memmove(dst.P<void>(), src.P<const void>(), n.U()); }

void FUN_00477b20(Arg) {}

}  // namespace PhoneCode
}  // namespace SG0
}  // namespace Impacto
