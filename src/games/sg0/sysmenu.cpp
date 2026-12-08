// The system menu of STEINS;GATE 0 (right click / START in a scene): the game screen shrinks into a monitor of
// MENUCHIP and twelve round buttons open around it. Instruction 00:44 (0x482760: 0 = init 0x457b80, 1 = the
// update of a frame 0x457bc0) and the drawing (0x4579e0 / 0x4571d0) are translated with the phone
// (phonecode.cpp); the screens the menu opens (save, load, backlog, config, tips, help) are the engine's menus.
#include "phone.h"

#include <algorithm>

#include "phoneglobals.h"
#include "../../data/savesystem.h"
#include "../../game.h"
#include "../../audio/audiochannel.h"
#include "../../audio/audiosystem.h"
#include "../../video/videosystem.h"
#include "../../video/videoplayer.h"
#include "../../profile/scriptvars.h"

#include <cstdlib>
#include "../../renderer/renderer.h"
#include "../../vm/interface/input.h"
#include "../../vm/thread.h"
#include "../../vm/expression.h"

namespace Impacto {
namespace SG0 {
namespace PhoneCode {

namespace {
int Sw(int offset) { return *reinterpret_cast<int*>(DAT_02ee7660 + offset); }
}  // namespace

// the movie library's movie: the engine plays and draws it (its frame counter for the seek bar)
uint32_t FUN_0042f0a0() { return (uint32_t)std::max(0, ScrWork[Profile::ScriptVars::SW_MOVIEFRAME]); }
uint32_t FUN_0042ebb0() {
  const int total = ScrWork[Profile::ScriptVars::SW_MOVIETOTALFRAME];
  return total > 0 ? (uint32_t)total : 0x7fffffffu;
}
// 0x42ef20: the movie's frame (the engine's player) over the whole render target, which the movie library shows in
// its screen
void FUN_0042ef20(Arg, Arg alpha) {
  if (Video::Players[0] && Video::Players[0]->IsPlaying) Video::Players[0]->Render(alpha.I() / 256.0f);
}
// 0x487a30 (only the sound library's update 0x42e390 asks it): a flag of the original's voice (0x2ed1d04 + channel *
// 0x1c40) that makes the library go to the next track like +0x3c of the request; BridgeLibraryAudio sets +0x3c
bool FUN_00487a30(Arg) { return false; }
int FUN_0042f970(Arg n) { return (int)(((uint32_t)std::rand() & 0x7fff) * n.U() >> 15); }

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
void FUN_00451810(Arg) {}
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

// 00:43 (0x4824d0): the system message box ("Overwrite this data?", "Exit the game?" with Yes / No). Type 0 / 1
// clear it, 2 sets the title, 3 adds a line, 4 a choice, 5 waits for the choice (ScrWork 0x2140), 6 / 7 fade it in
// / out (alpha ScrWork 0x3430). Mode 1 opens a message over another one (0x457dc0 keeps and restores the first).
// The original repeats the instruction (0x2ed13a0) while it waits or fades.
bool SystemMesInstruction(Vm::Sc3VmThread* thread) {
  auto I32 = [](uint32_t a) -> int32_t& { return *reinterpret_cast<int32_t*>(Sg0Emu::At(a)); };
  int32_t& active = I32(0x02ee6fc0);
  int32_t& closing = I32(0x02ee6fc4);
  int32_t& state = I32(0x02ee6fc8);
  int& alpha = *reinterpret_cast<int*>(DAT_02ee7660 + 0x3430);
  const uint32_t start = thread->IpOffset;
  const uint8_t* ip = thread->GetIp();
  uint8_t type = ip[2];
  const uint8_t mode = ip[3];
  thread->IpOffset += 4;
  auto again = [&] {
    thread->IpOffset = start;
    return true;
  };
  if (mode == 0) {
    active = 1;
    if (type > 7) return false;
  } else if (mode != 1 || active == 0) {
    if (type > 7) return false;
  } else {
    const int kept = FUN_00457dc0(1);
    state = kept == 0x100 ? 5 : 0;
    type = 7;
  }
  switch (type) {
    case 0:
    case 1:
      FUN_00458780(type);
      return false;
    case 2:
      FUN_00458670(Vm::ExpressionEval(thread));
      return false;
    case 3:
    case 4: {
      const uint8_t* p = thread->GetIp();
      const uint32_t str = FUN_0047f1f0(thread->ScriptBufferId, (uint32_t)(p[0] | (p[1] << 8)));
      thread->IpOffset += 2;
      if (type == 3)
        FUN_004589b0(str);
      else
        FUN_004589f0(str);
      return false;
    }
    case 5: {
      I32(0x02ee6fbc) = 1;
      BridgeInput();
      const bool chosen = FUN_004587c0() != 0;
      Vm::Interface::PADinputButtonWentDown = *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x01979f10));
      ClearMouse();
      if (chosen || FUN_004919d0(0x70d) == 1) return false;
      return again();
    }
    case 6:
      if ((uint32_t)alpha > 0xff) return false;
      alpha += 0x10;
      break;
    case 7:
      if (alpha != 0 && state != 4) {
        alpha -= 0x10;
        return again();
      }
      if (closing == 0) {
        if (mode != 1 || active == 0) return false;
        active = 0;
        closing = 1;
        return again();
      }
      if (state != 4) FUN_00457dc0(0);
      if (state == 5) {
        alpha = 0;
        state = 4;
      } else if (state != 4) {
        closing = 0;
        state = 0;
        return false;
      }
      if ((uint32_t)alpha > 0xff) {
        closing = 0;
        state = 0;
        return false;
      }
      alpha += 0x10;
      break;
  }
  if (alpha > 0x100) alpha = 0x100;
  return again();
}

void RenderSystemMessage() {
  const int alpha = *reinterpret_cast<int*>(DAT_02ee7660 + 0x3430);
  if (alpha != 0) FUN_00458200(alpha);
}

// 10:21 (0x485b80): 0 / 3 count what was seen (0x451000)
void ClearListInstruction(Vm::Sc3VmThread* thread) {
  thread->IpOffset += 2;
  const uint8_t type = *thread->GetIp();
  thread->IpOffset++;
  if (type == 0 || type == 3) {
    FUN_0042a4f0();  // the album table (the original counts it at the start, 0x42a4f0)
    FUN_00451000();
  }
}

// The sound library plays through the BGM channel request of the original (0x2ed16e0 + channel * 0x98, channel
// DAT_00dde0ec): +0 track (-1 stops), +4 loop, +0xc play request; the audio thread of the original answers with +0x38
// (1 while playing) and +0x3c (the track played through, the library then picks the next one). Here the track plays
// on the engine's BGM channel once (the library repeats it itself).
void BridgeLibraryAudio() {
  const uint32_t ch = *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x00dde0ec)) & 1;
  int32_t* req = reinterpret_cast<int32_t*>(Sg0Emu::At(0x02ed16e0 + ch * 0x98));
  Audio::AudioChannel* channel = Audio::Channels[Audio::AC_BGM0 + ch].get();
  static bool started = false;
  if (req[3] != 0) {
    req[3] = 0;
    if (req[0] >= 0) {
      channel->Play("bgm", (uint32_t)req[0], false, 0.0f);
      started = true;
      req[0xe] = 1;
      req[0xf] = 0;
    }
  } else if (req[0] == -1 && started) {
    channel->Stop(0.0f);
    started = false;
    req[0xe] = 0;
  }
  if (started && channel->GetState() != Audio::ACS_Playing) {
    started = false;
    req[0xe] = 0;
    req[0xf] = 1;
  }
}

// 10:1F (0x485b00) CG: 0 init 0x42c530, 1 update 0x42c630, 3 0x42e2b0; 10:1D (0x485aa0) sound: 0 0x42d220, 1
// 0x42d3c0; 10:20 (0x485b40) movie: 0 0x42cda0, 1 0x42ce10
void LibraryInstruction(Vm::Sc3VmThread* thread, int opcode) {
  thread->IpOffset += 2;
  const uint8_t type = *thread->GetIp();
  thread->IpOffset++;
  const bool update = type == 1;
  if (update) BridgeInput();
  switch (opcode) {
    case 0x1f:
      if (type == 0) {
        FUN_0042a4f0();
        FUN_0042c530();
      } else if (type == 1) {
        FUN_0042c630();
      } else if (type == 3) {
        FUN_0042e2b0();
      }
      break;
    case 0x1d:
      if (type == 0) FUN_0042d220();
      else if (type == 1) FUN_0042d3c0();
      break;
    case 0x20:
      if (type == 0) FUN_0042cda0();
      else if (type == 1) FUN_0042ce10();
      break;
  }
  BridgeLibraryAudio();
  if (update) {
    Vm::Interface::PADinputButtonWentDown = *reinterpret_cast<uint32_t*>(Sg0Emu::At(0x01979f10));
    ClearMouse();
  }
}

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
// screen is taken once, on the first frame of the menu. The backlog screen (ScrWork 0x2190 = 1) goes under the
// engine's menus (the engine backlog draws the entries over it), the rest over them (the save screen over the title).
void RenderSystemMenuLayer(bool afterMenus) {
  const bool backlog = Sw(0x2190) == 1;
  if (afterMenus == backlog) return;
  static bool open = false;
  if (Sw(0x217c) != 0) {
    if (!open) CaptureScreen();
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
