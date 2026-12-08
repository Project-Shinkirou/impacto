#pragma once
// STEINS;GATE (Steam) instructions whose operands differ from the Chaos;Child PC dialect they otherwise share.
// Header-only on purpose (like the opcode tables): vm.cpp is the only user.
#include "vm.h"
#include "thread.h"
#include "expression.h"
#include "../log.h"
#include "../mem.h"
#include "inst_misc.h"
#include "../ui/ui.h"
#include "../profile/scriptvars.h"
#include "../profile/ui/helpmenu.h"
#include "../games/sghd/phone.h"
#include "../games/sghd/timeleap.h"
#include "../games/sghd/movielibrary.h"
#include "../games/sghd/soundlibrary.h"
#include "../games/sghd/cglibrary.h"

namespace Impacto {

namespace Vm {

namespace SghdDetail {

// Operand kinds: b = u8, h = u16 (labels, return ids, strings), E = expression.
inline void SkipOperands(Sc3VmThread* thread, const char* shape) {
  for (; *shape; ++shape) {
    switch (*shape) {
      case 'b':
        thread->IpOffset += 1;
        break;
      case 'h':
        thread->IpOffset += 2;
        break;
      case 'E':
        (void)ExpressionEval(thread);
        break;
    }
  }
}

struct SubShape {
  int type;
  const char* shape;
};

// Group instructions: one type byte, then operands that depend on the type. Unknown types cannot be skipped safely
// (the stream would desynchronize), so they are logged once and the operand-less form is assumed.
template <size_t N>
inline void RunGroup(Sc3VmThread* thread, const char* name, const SubShape (&shapes)[N]) {
  [[maybe_unused]] const uint8_t group = *thread->GetIp() & 0x7F;
  [[maybe_unused]] const uint8_t op = thread->GetIp()[1];
  thread->IpOffset += 2;
  const int type = *thread->GetIp();
  thread->IpOffset += 1;
  for (const SubShape& s : shapes) {
    if (s.type == type) {
      SkipOperands(thread, s.shape);
      ImpLogSlow(LogLevel::Warning, LogChannel::VMStub, "STUB SGHD instruction {:s}(type: {:#x}) ({:02x}:{:02x})\n",
                 name, type, group, op);
      return;
    }
  }
  ImpLogSlow(LogLevel::Error, LogChannel::VM, "SGHD instruction {:s} has unknown type {:#x} ({:02x}:{:02x})\n", name,
             type, group, op);
}

}  // namespace SghdDetail

// 10:37: phone / mail / @channel group.
inline void InstSghdGroup1037(Sc3VmThread* thread, float dt) { SGHD::Phone::Instruction(thread); }

// Instructions that take one byte and have no other effect that is understood yet (10:1B).
inline void InstSghdSkipByte(Sc3VmThread* thread, float dt) {
  thread->IpOffset += 2;
  [[maybe_unused]] const int arg = *thread->GetIp();
  thread->IpOffset += 1;
  ImpLogSlow(LogLevel::Warning, LogChannel::VMStub, "STUB SGHD one-byte instruction (arg: {:#x})\n", arg);
}

// 10:3F: one byte that tells the native engine a menu opens or closes. The scripts pair the values around each screen:
// 3/4 save, load and quick load, 5/6 TIPS, 17/18 system menu, 21/22 options, 19 backlog.
// Only 4 matters here: when the save or load screen was opened from the system menu, the script sets
// SW_SYSSUBMENUALPHA to 256 and on Back only counts SW_SYSSUBMENUCT down and returns, leaving the alpha at 256 (the
// native engine closes the screen on this signal). The MO6TWPC save menu follows the alpha, so clear it here; the
// paths that fade the alpha themselves have already done so, and the title screen path uses SW_FILEALPHA instead.
inline void InstSghdMenuSignal(Sc3VmThread* thread, float dt) {
  thread->IpOffset += 2;
  const int type = *thread->GetIp();
  thread->IpOffset += 1;
  if (type == 13 || type == 14) SGHD::Phone::SetSceneMouse(type == 13);
  if (type == 4) {
    using namespace Impacto::Profile::ScriptVars;
    const int no = ScrWork[SW_SYSSUBMENUNO];
    if (no == 0 || no == 3 || no == 4) ScrWork[SW_SYSSUBMENUALPHA] = 0;
  }
  ImpLogSlow(LogLevel::Debug, LogChannel::VM, "SGHD instruction 10:3F(type: {:d})\n", type);
}

// 10:13 (Option, operands as in CC). The scripts open CONFIG through SW_SYSSUBMENUALPHA (0 -> 256 in 16 frames, from
// the system menu and from the title) and then call Option(Main) every frame until SF_SUBMENUEXIT, which only the
// native options screen raises. There is no S;G options screen yet, so without an exit the game would wait forever
// behind an invisible screen: raise the exit as soon as the submenu has faded in (same idea as the MO6TWPC fallback in
// the MO6TW options menu). The script then fades out and returns to where CONFIG was chosen.
inline void InstSghdOption(Sc3VmThread* thread, float dt) {
  const int type = thread->GetIp()[2];
  if (type == 1 && !UI::OptionsMenuPtr) {
    using namespace Impacto::Profile::ScriptVars;
    if (ScrWork[SW_SYSSUBMENUALPHA] >= 256) SetFlag(SF_SUBMENUEXIT, true);
  } else if (type == 4 && !UI::OptionsMenuPtr) {
    thread->IpOffset += 3;  // ResetToDefault (the CONFIG "DEFAULT" dialog) needs an options screen
    return;
  }
  InstOption(thread, dt);
}

// 10:1A (Help, operands as in CC). HELP has the same protocol as CONFIG: Help(Init), then Help(Main) every frame until
// SF_SUBMENUEXIT. Without a help screen in the profile, end it once the submenu is fully shown (see InstSghdOption).
inline void InstSghdHelp(Sc3VmThread* thread, float dt) {
  const int type = thread->GetIp()[2];
  if (type == 1 && Profile::HelpMenu::Type == UI::HelpMenuType::None) {
    using namespace Impacto::Profile::ScriptVars;
    if (ScrWork[SW_SYSSUBMENUALPHA] >= 256) SetFlag(SF_SUBMENUEXIT, true);
  }
  InstHelp(thread, dt);
}

// 00:4C: type byte, one expression when the type is 0.
inline void InstSghdUnk004C(Sc3VmThread* thread, float dt) {
  thread->IpOffset += 2;
  const int type = *thread->GetIp();
  thread->IpOffset += 1;
  if (type == 0) (void)ExpressionEval(thread);
  ImpLogSlow(LogLevel::Warning, LogChannel::VMStub, "STUB SGHD instruction 00:4C(type: {:#x})\n", type);
}

// 10:3A (0x468480): six expressions, the two times of a time leap and the buffer of its flip clock (0x41a140).
inline void InstSghdTimeLeapDates(Sc3VmThread* thread, float dt) {
  thread->IpOffset += 2;
  int v[6];
  for (int& x : v) x = ExpressionEval(thread);
  SGHD::TimeLeap::Start(v);
}

// 10:1F (0x467410): CG LIBRARY, type 0 opens it, type 1 runs it for a frame (CC: AlbumMenu).
inline void InstSghdCgLibrary(Sc3VmThread* thread, float dt) {
  thread->IpOffset += 2;
  const uint8_t type = *thread->GetIp();
  thread->IpOffset += 1;
  if (type == 0) SGHD::CgLibrary::Init();
  if (type == 1) SGHD::CgLibrary::Update();
}

// 10:1D (0x4673b0): SOUND LIBRARY, type 0 opens it, type 1 runs it for a frame (CC: MusicMenu).
inline void InstSghdSoundLibrary(Sc3VmThread* thread, float dt) {
  thread->IpOffset += 2;
  const uint8_t type = *thread->GetIp();
  thread->IpOffset += 1;
  if (type == 0) SGHD::SoundLibrary::Init();
  if (type == 1) SGHD::SoundLibrary::Update();
}

// 10:20 (0x467450): MOVIE LIBRARY, type 0 opens it, type 1 runs it for a frame (CC: MovieMenu).
inline void InstSghdMovieLibrary(Sc3VmThread* thread, float dt) {
  thread->IpOffset += 2;
  const uint8_t type = *thread->GetIp();
  thread->IpOffset += 1;
  if (type == 0) SGHD::MovieLibrary::Init();
  if (type == 1) SGHD::MovieLibrary::Update();
}

// 10:38: text pages of the phone's attachments (type byte, a label when the type is 0).
inline void InstSghdGroup1038(Sc3VmThread* thread, float dt) { SGHD::Phone::Instruction1038(thread); }

}  // namespace Vm

}  // namespace Impacto
