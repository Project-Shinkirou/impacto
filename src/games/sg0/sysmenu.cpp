// The system menu of STEINS;GATE 0 (right click / START in a scene): the game screen shrinks into a monitor of
// MENUCHIP and twelve round buttons open around it. Instruction 00:44 (0x482760: 0 = init 0x457b80, 1 = the
// update of a frame 0x457bc0) and the drawing (0x4579e0 / 0x4571d0) are translated with the phone
// (phonecode.cpp); the screens the menu opens (save, load, backlog, config, tips, help) are the engine's menus.
#include "phone.h"

#include <algorithm>

#include "phoneglobals.h"
#include "../../data/savesystem.h"
#include "../../game.h"
#include "../../log.h"
#include "../../renderer/renderer.h"
#include "../../vm/interface/input.h"
#include "../../vm/thread.h"

namespace Impacto {
namespace SG0 {
namespace PhoneCode {

namespace {
int Sw(int offset) { return *reinterpret_cast<int*>(DAT_02ee7660 + offset); }
}  // namespace

// 0x479090: 1 while there is no quick save (QUICK LOAD is greyed out)
int FUN_00479090() {
  for (int i = 0; i < SaveSystem::MaxSaveEntries; i++)
    if (SaveSystem::GetSaveStatus(SaveSystem::SaveType::Quick, i) != 0) return 0;
  return 1;
}

// draw state switches (0x44b390 / 0x44b3a0 / 0x44b3b0) and the system sound (0x489c20 / 0x489c30, empty on PC)
void FUN_0044b390() {}
void FUN_0044b3a0() {}
void FUN_0044b3b0() {}
void FUN_00489c20(Arg) {}
void FUN_00489c30(Arg) {}

// The screens of the system menu layer (0x4579e0): drawn by the engine's menus.
void FUN_0042bf10(Arg) {}
void FUN_0042c830(Arg) {}
void FUN_0042d770(Arg) {}
void FUN_004504c0(Arg) {}
void FUN_00451810(Arg) {}
void FUN_00451fe0(Arg) {}
void FUN_00452910(Arg) {}
void FUN_00458d30(Arg) {}
void FUN_0045c1b0() {}

// 0x456f70 (hand ported, Ghidra lost the arguments of the last draw): the monitor. The game screen (render target
// 8) is drawn into the monitor of MENUCHIP in render target 9, which is drawn over the screen zoomed from full size
// (ScrWork[2142] = 0) to the monitor (ScrWork[2142] = 96).
void FUN_00456f70() {
  if (FUN_004919d0(0x4f3)) return;
  const int ct = Sw(0x2178);
  FUN_0044b5a0(9);
  FUN_0044cba0(0x60, 0.0f, 0.0f, 1920.0f, 1080.0f, 0.0f, 0.0f, 0xffffff, 0x100, 1);
  FUN_0044f270(0xd0, 0.0f, 0.0f, 1920.0f, 1080.0f, 534.0f, 204.0f, 1686.0f, 852.0f, 0xffffff, 0x100, 1);
  FUN_0044cba0(0x60, 0.0f, 1086.0f, 1920.0f, 1080.0f, 0.0f, 0.0f, 0xffffff, ct * 3, 1);
  FUN_0044b5a0(8);
  // constants of the original: 0x5495a0 1/64, 0x54a6e4 -340, 0x54a6e8 -890, 0x54a6ac 720, 0x54a6cc 1280
  const float t = 1.0f - std::min(1.0f, (float)ct * 0.015625f);
  const int y0 = (int)(t * -340.0f), x0 = (int)(t * -889.99994f);
  const float y1 = (float)((int)(t * 719.99988f) + 0x438) + (float)y0;
  const float x1 = (float)((int)(t * 1279.9998f) + 0x780) + (float)x0;
  FUN_0044f270(0xd1, 0.0f, 0.0f, 1920.0f, 1080.0f, (float)x0, (float)y0, x1, y1, 0xffffff, 0x100, 1);
}

}  // namespace PhoneCode

namespace Phone {

using namespace PhoneCode;

// 00:44 (0x482760)
void SystemMenuInstruction(Vm::Sc3VmThread* thread) {
  thread->IpOffset += 2;
  const uint8_t type = *thread->GetIp();
  thread->IpOffset++;
  if (type == 0) {
    FUN_00457b80();
    ClearMouse();
    Vm::Interface::PADinputButtonWentDown = 0;
  } else if (type == 1) {
    BridgeInput();
    FUN_00457bc0();
    // the menu turns clicks into the confirm / cancel buttons the script waits for
    Vm::Interface::PADinputButtonWentDown = *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x01979f10));
    ClearMouse();
  }
}

// The system menu layer (draw component 10 of the original, 0x48bf90)
// The scene stops being drawn while the menu is open (the original keeps its last frame in render target 8): the
// screen is taken once, on the first frame of the menu.
void RenderSystemMenuLayer() {
  static bool open = false;
  if (Sw(0x217c) != 0) {
    if (!open) {
      CaptureScreen();
      std::string order;
      for (auto c : Game::DrawComponents) {
        if (c == Game::DrawComponentType::None) break;
        order += std::to_string((int)c) + " ";
      }
      ImpLog(LogLevel::Debug, LogChannel::General, "SG0 sysmenu open: components {}\n", order);
    }
    open = true;
    FUN_00456f70();
  } else {
    open = false;
  }
  FUN_004579e0();
}

}  // namespace Phone
}  // namespace SG0
}  // namespace Impacto
