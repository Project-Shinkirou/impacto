#pragma once
// STEINS;GATE 0 (Steam) instructions whose operands or meaning differ from STEINS;GATE (Steam), whose dialect it
// otherwise shares. Header-only on purpose (like the opcode tables): vm.cpp is the only user.
// Addresses are functions of the S;G0 Game.exe (opcode tables 0xdcc198 system, 0xdcc320 user 1).
#include "inst_sghd.h"
#include "../games/sg0/phone.h"
#include "../inputsystem.h"
#include "../util.h"
#include "../profile/game.h"
#include "../profile/vm.h"
#include "inst_controlflow.h"
#include "inst_dialogue.h"
#include "../mem.h"
#include "interface/input.h"

namespace Impacto {

namespace Vm {

namespace Sg0Detail {

inline uint16_t ReadU16(Sc3VmThread* thread) {
  const uint16_t v = SDL_Swap16LE(UnalignedRead<uint16_t>(thread->GetIp()));
  thread->IpOffset += 2;
  return v;
}

inline uint8_t ReadU8(Sc3VmThread* thread) {
  const uint8_t v = *thread->GetIp();
  thread->IpOffset += 1;
  return v;
}

// Pushes the return id of the current script buffer and continues at labelAdr of scriptBufferId (the original stores
// the return label and the buffer at thread + 0x30 / + 0x50, at most 8 deep).
inline void PushAndJump(Sc3VmThread* thread, uint16_t retNum, uint32_t scriptBufferId, uint32_t labelAdr) {
  if (thread->CallStackDepth == MaxCallStackDepth) {
    ImpLog(LogLevel::Error, LogChannel::VM, "SG0 conditional call: call stack overflow\n");
    return;
  }
  if (Profile::Vm::UseReturnIds) {
    thread->ReturnIds[thread->CallStackDepth] = retNum;
  } else {
    thread->ReturnAddresses[thread->CallStackDepth] = thread->IpOffset;
  }
  thread->ReturnScriptBufferIds[thread->CallStackDepth++] = thread->ScriptBufferId;
  thread->ScriptBufferId = scriptBufferId;
  thread->IpOffset = labelAdr;
}

}  // namespace Sg0Detail

// 00:53 (0x47f4d0): one byte, an expression and a label that the original reads and ignores.
inline void InstSg0Unk0053(Sc3VmThread* thread, float dt) {
  thread->IpOffset += 3;
  (void)ExpressionEval(thread);
  thread->IpOffset += 2;
}

// 00:54 (0x47f510): CallIfFlag(value, flag, label, return id): call the local label when the flag equals the value.
inline void InstSg0CallIfFlag(Sc3VmThread* thread, float dt) {
  using namespace Sg0Detail;
  thread->IpOffset += 2;
  const uint8_t value = ReadU8(thread);
  const int flag = ExpressionEval(thread);
  const uint32_t labelAdr = ScriptGetLabelAddress(thread->ScriptBufferId, ReadU16(thread));
  const uint16_t retNum = ReadU16(thread);
  if (GetFlag(flag) == (bool)value) PushAndJump(thread, retNum, thread->ScriptBufferId, labelAdr);
}

// 00:55 (0x47f5c0): JumpFarIfFlag(value, flag, script buffer, label).
inline void InstSg0JumpFarIfFlag(Sc3VmThread* thread, float dt) {
  using namespace Sg0Detail;
  thread->IpOffset += 2;
  const uint8_t value = ReadU8(thread);
  const int flag = ExpressionEval(thread);
  const int scriptBufferId = ExpressionEval(thread);
  const uint32_t labelAdr = ScriptGetLabelAddress(scriptBufferId, ReadU16(thread));
  if (GetFlag(flag) == (bool)value) {
    thread->ScriptBufferId = scriptBufferId;
    thread->IpOffset = labelAdr;
  }
}

// 00:56 (0x47f640): CallFarIfFlag(value, flag, script buffer, label, return id).
inline void InstSg0CallFarIfFlag(Sc3VmThread* thread, float dt) {
  using namespace Sg0Detail;
  thread->IpOffset += 2;
  const uint8_t value = ReadU8(thread);
  const int flag = ExpressionEval(thread);
  const int scriptBufferId = ExpressionEval(thread);
  const uint32_t labelAdr = ScriptGetLabelAddress(scriptBufferId, ReadU16(thread));
  const uint16_t retNum = ReadU16(thread);
  if (GetFlag(flag) == (bool)value) PushAndJump(thread, retNum, scriptBufferId, labelAdr);
}

// 00:58 (0x47f770): mouse on jump. Types 2 / 3 take a rectangle (x, y, w, h) and jump when it is clicked (2) or only
// hovered (3); the other types take a button mask (1 left, 2 right, 4 middle, 8 wheel up, 0x100000 wheel down,
// 0x200000 any button) and jump when "the mask went down" equals the type.
inline void InstSg0MouseOnJump(Sc3VmThread* thread, float dt) {
  using namespace Sg0Detail;
  thread->IpOffset += 2;
  const uint8_t type = ReadU8(thread);
  int rect[4] = {};
  int mask = 0;
  if (type == 2 || type == 3) {
    for (int& v : rect) v = ExpressionEval(thread);
  } else {
    mask = ExpressionEval(thread);
  }
  const uint32_t labelAdr = ScriptGetLabelAddress(thread->ScriptBufferId, ReadU16(thread));

  using namespace Impacto::Input;
  if (type == 2 || type == 3) {
    // the script rectangles are in the 1280x720 space of the original
    const float scale = Profile::Game::DesignWidth / 1280.0f;
    const RectF area(rect[0] * scale, rect[1] * scale, rect[2] * scale, rect[3] * scale);
    const bool inside = area.ContainsPoint(CurMousePos);
    const bool clicked = inside && MouseButtonWentDown[SDL_BUTTON_LEFT];
    if ((type == 2 && clicked) || (type == 3 && inside && !clicked)) thread->IpOffset = labelAdr;
    return;
  }
  bool down = false;
  if ((mask & 0x200000) && (MouseButtonWentDown[SDL_BUTTON_LEFT] || MouseButtonWentDown[SDL_BUTTON_RIGHT] ||
                            MouseButtonWentDown[SDL_BUTTON_MIDDLE]))
    down = true;
  if ((mask & 1) && MouseButtonWentDown[SDL_BUTTON_LEFT]) down = true;
  if ((mask & 2) && MouseButtonWentDown[SDL_BUTTON_RIGHT]) down = true;
  if ((mask & 4) && MouseButtonWentDown[SDL_BUTTON_MIDDLE]) down = true;
  if ((mask & 8) && MouseWheelDeltaY > 0) down = true;
  if ((mask & 0x100000) && MouseWheelDeltaY < 0) down = true;
  if ((bool)type == down) thread->IpOffset = labelAdr;
}

// 00:59 (0x47f980): keyboard on jump(type, key, mode, label). Bit 1 of the type picks a configurable key (KBcustom)
// instead of a key code; mode 0 tests "is down", 1 "went down"; the jump is taken when the result equals bit 0.
inline void InstSg0KeyboardOnJump(Sc3VmThread* thread, float dt) {
  using namespace Sg0Detail;
  thread->IpOffset += 2;
  const uint8_t type = ReadU8(thread);
  const int key = ExpressionEval(thread);
  const int mode = ExpressionEval(thread);
  const uint32_t labelAdr = ScriptGetLabelAddress(thread->ScriptBufferId, ReadU16(thread));
  if (mode != 0 && mode != 1) {
    if (type & 1) thread->IpOffset = labelAdr;  // the original compares against an unset result
    return;
  }
  using namespace Impacto::Input;
  std::span<const bool> keys = mode == 0 ? std::span<const bool>(KeyboardButtonIsDown)
                                         : std::span<const bool>(KeyboardButtonWentDown);
  bool result;
  if (type & 2) {
    result = Interface::GetKbCustom(key, [&](KeyboardScanCode code) { return keys[code]; });
  } else {
    result = key >= 0 && key < (int)keys.size() && keys[key];
  }
  if (result == (bool)(type & 1)) thread->IpOffset = labelAdr;
}

// 01:0D MesMain (0x47c620): flag 1611 is up while a message waits for the player, which is when the phone can be
// opened (_Startup_win checks it before it raises the phone request 1600).
inline void InstSg0MesMain(Sc3VmThread* thread, float dt) {
  SetFlag(1611, 1);
  const uint32_t ip = thread->IpOffset;
  InstMesMain(thread, dt);
  if (thread->IpOffset != ip) SetFlag(1611, 0);
}

// 00:44 (0x482760): the system menu of S;G0 (games/sg0/sysmenu.cpp)
inline void InstSg0SystemMenu(Sc3VmThread* thread, float dt) { SG0::Phone::SystemMenuInstruction(thread); }

// 10:23 (0x485f10): the save / load menu of S;G0 (games/sg0/savemenu.cpp)
inline void InstSg0SaveMenu(Sc3VmThread* thread, float dt) { SG0::Phone::SaveMenuInstruction(thread); }

// 10:13 (0x4858c0): the CONFIG screen of S;G0 (games/sg0/config.cpp)
inline void InstSg0Config(Sc3VmThread* thread, float dt) { SG0::Phone::ConfigInstruction(thread); }

// 00:43 (0x4824d0): the system message box of S;G0 (games/sg0/sysmenu.cpp)
inline void InstSg0SystemMes(Sc3VmThread* thread, float dt) {
  if (SG0::Phone::SystemMesInstruction(thread)) BlockCurrentScriptThread = true;
}

// 10:21 (0x485b80): the clear list of S;G0 (games/sg0/sysmenu.cpp)
inline void InstSg0ClearList(Sc3VmThread* thread, float dt) { SG0::Phone::ClearListInstruction(thread); }

// 10:1F / 10:1D / 10:20: the CG, sound and movie libraries of S;G0 (games/sg0/sysmenu.cpp)
inline void InstSg0CgLibrary(Sc3VmThread* thread, float dt) { SG0::Phone::LibraryInstruction(thread, 0x1f); }
inline void InstSg0SoundLibrary(Sc3VmThread* thread, float dt) { SG0::Phone::LibraryInstruction(thread, 0x1d); }
inline void InstSg0MovieLibrary(Sc3VmThread* thread, float dt) { SG0::Phone::LibraryInstruction(thread, 0x20); }

// 01:0E (0x47ce10): SetMesModeFormat, and its table for the original text layout of the S;G0 TIPS text
inline void InstSg0SetMesModeFormat(Sc3VmThread* thread, float dt) {
  SG0::Phone::MesModeFormat(thread);
  InstSetMesModeFormat(thread, dt);
}

// 10:33 (0x486540): the TIPS screen of S;G0 (games/sg0/tips.cpp)
inline void InstSg0Tips(Sc3VmThread* thread, float dt) { SG0::Phone::TipsInstruction(thread); }

// 10:37 (0x482df0): the phone and the RINE messenger (games/sg0/phone.h).
inline void InstSg0Group1037(Sc3VmThread* thread, float dt) { SG0::Phone::Instruction(thread); }

// 10:38 (0x4831a0): type byte, a label when the type is 0. Not used by the shipped scripts.
inline void InstSg0Group1038(Sc3VmThread* thread, float dt) {
  static constexpr SghdDetail::SubShape Shapes[] = {{0x00, "h"}};
  SghdDetail::RunGroup(thread, "SG0 10:38", Shapes);
}

}  // namespace Vm

}  // namespace Impacto
