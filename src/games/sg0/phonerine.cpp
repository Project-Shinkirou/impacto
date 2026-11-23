// STEINS;GATE 0 phone, hand ported parts: instruction 10:37 (Game.exe 0x482df0) and the reader of RINE conversations
// (0x476d50, 0x477040). A conversation is a block of the script (label set by 10:37 0A) that the phone reads itself,
// one step per click, instead of the VM running it:
//   10 37 0C E E          a reply choice starts: sender, kind (0 text replies, else stickers)
//   10 37 0D E u16        a reply: text / sticker, label the conversation continues at when it is picked
//   10 37 0E              the replies are complete: the player picks one (0x476a00)
//   10 37 0F E E E        a message is added to the conversation (0x473560)
//   00 12 E / 00 13 E     a flag is set / reset (the replies change the story through these)
//   10 37 0B              the conversation ends; 10 37 0C another choice; 10 37 0D / 0E out of place: stop
// DAT_0197bfe0 is the read position: an offset into script buffer DAT_0198a2f4 here, a pointer in the original.
#include "phone.h"

#include "phoneglobals.h"
#include "../../vm/expression.h"
#include "../../vm/thread.h"
#include "../../vm/vm.h"

namespace Impacto {
namespace SG0 {
namespace PhoneCode {

using namespace Impacto::Vm;

namespace {

const uint8_t* Read() { return ScriptBuffers[DAT_0198a2f4].data() + DAT_0197bfe0; }

// 0x42fb00 on a thread reading at DAT_0197bfe0: evaluates an expression and moves the position past it
int Eval() {
  Sc3VmThread thread;
  thread.ScriptBufferId = DAT_0198a2f4;
  thread.IpOffset = DAT_0197bfe0;
  const int v = ExpressionEval(&thread);
  DAT_0197bfe0 = thread.IpOffset;
  return v;
}

int& Sw(int offset) { return *reinterpret_cast<int*>(DAT_02ee7660 + offset); }

}  // namespace

// 0x477040: reads the replies of a choice (at most 3).
void FUN_00477040() {
  DAT_0197bfd4 = 0;
  DAT_0197bfdc = 0;
  const uint8_t* p = Read();
  if (p[0] == 0x10 && p[1] == 0x37) {
    if (p[2] == 0x63) return;
    if (p[2] == 0x0c) {
      DAT_0197bfe0 += 3;
      DAT_0197bf9c = Eval();
      DAT_0197bfa0 = Eval();
      uint8_t sub = 0;
      for (;;) {
        p = Read();
        if (p[0] != 0x10 || p[1] != 0x37) {
          Sw(0x6800) = 99;
          return;
        }
        sub = p[2];
        if (sub == 0x63) return;
        if (sub != 0x0d) break;
        if (2 < DAT_0197bfdc) {
          Sw(0x6800) = 99;
          return;
        }
        DAT_0197bfe0 += 3;
        const int reply = Eval();
        const uint32_t i = DAT_0197bfdc;
        (&DAT_0197bfa4)[i * 4] = reply;
        p = Read();
        (&DAT_0197bfa8)[i * 4] = (uint32_t)(p[0] | (p[1] << 8));
        DAT_0197bfe0 += 2;
        if (DAT_0197bfa0 == 0) {
          uint32_t width = 0x14a;
          const uint32_t str = FUN_0047f1f0(DAT_0197afd0, DAT_0197bf84 + reply);
          const int lines = FUN_0045d9d0(&width, str, 0x1e);
          (&DAT_0197bfac)[i * 4] = lines;
          (&DAT_0197bfb0)[i * 4] = width;
        }
        DAT_0197bfdc = i + 1;
      }
      if (sub == 0x0e && DAT_0197bfdc != 0) {
        DAT_0197bfe0 += 3;
        Sw(0x6800) = (Sw(0x6800) != 0) + 1;
        if (DAT_0197bfa0 != 0) {
          DAT_0198a2dc = 2;
          return;
        }
        FUN_004772a0();
        return;
      }
      Sw(0x6800) = 99;
      return;
    }
  }
  Sw(0x6800) = 99;
}

// 0x476d50: one step of the conversation after a reply, on a click / the confirm button.
void FUN_00476d50() {
  if ((DAT_01979f10 & DAT_0197a1d4) == 0 && (DAT_032fc7a0 & 1) == 0) return;
  const uint8_t* p = Read();
  uint32_t sub;
  if (p[0] == 0x10 && p[1] == 0x37) {
    sub = p[2];
  } else {
    if (p[0] == 0x00 && (p[1] == 0x12 || p[1] == 0x13)) {  // SetFlag / ResetFlag
      const bool set = p[1] == 0x12;
      DAT_0197bfe0 += 2;
      FUN_00491b90(Eval(), set ? 1 : 0);
      return;
    }
    sub = 99;
    Sw(0x6800) = 99;
  }
  switch (sub) {
    case 0x0b:
      FUN_00491b90(0x4b5, 0);
      FUN_00475810();
      DAT_0198a2f8 = 0xffff;
      Sw(0x6728) = 1;
      Sw(0x6800) = 0;
      break;
    case 0x0c:
      FUN_00491b90(0x4b5, 0);
      FUN_00477040();
      break;
    case 0x0d:
    case 0x0e:
      Sw(0x6800) = 99;
      break;
    case 0x0f: {
      DAT_0197bfe0 += 3;
      const int a = Eval();
      const int b = Eval();
      const int c = Eval();
      FUN_00473560(a, b, c);
      FUN_00491b90(0xab5, 0);
      Sw(0x6800) = 3;
      FUN_00491b90(0x4b5, 1);
    } break;
    default:
      break;
  }
}

}  // namespace PhoneCode

namespace Phone {

using namespace PhoneCode;

namespace {
uint16_t U16(Sc3VmThread* thread) {
  const uint8_t* p = thread->GetIp();
  thread->IpOffset += 2;
  return (uint16_t)(p[0] | (p[1] << 8));
}
const uint8_t* LabelArg(Sc3VmThread* thread) { return Sg0Emu::LabelPtr(thread->ScriptBufferId, U16(thread)); }
}  // namespace

// 0x482df0
void Instruction(Sc3VmThread* thread) {
  thread->IpOffset += 2;
  const uint8_t type = *thread->GetIp();
  thread->IpOffset++;
  switch (type) {
    case 0x00: {
      const ushort* a = reinterpret_cast<const ushort*>(LabelArg(thread));
      const ushort* b = reinterpret_cast<const ushort*>(LabelArg(thread));
      const ushort* c = reinterpret_cast<const ushort*>(LabelArg(thread));
      const ushort* d = reinterpret_cast<const ushort*>(LabelArg(thread));
      const byte* e = LabelArg(thread);
      const ushort* f = reinterpret_cast<const ushort*>(LabelArg(thread));
      const ushort* g = reinterpret_cast<const ushort*>(LabelArg(thread));
      FUN_00476410(thread->ScriptBufferId, const_cast<ushort*>(a), const_cast<ushort*>(b), const_cast<ushort*>(c),
                   const_cast<ushort*>(d), const_cast<byte*>(e), const_cast<ushort*>(f), const_cast<ushort*>(g));
    } break;
    case 0x01:
      FUN_004705d0();
      break;
    case 0x02:
      BridgeInput();
      FUN_00472b50();
      ConsumeInput();
      BridgeAudio();
      break;
    case 0x03:
      FUN_00470090();
      break;
    case 0x04:
      FUN_00470a10();
      break;
    case 0x0a:
      FUN_00477310(thread->ScriptBufferId, U16(thread));
      break;
    case 0x0b:
      FUN_00476940();
      break;
    case 0x0c:  // random RINE messages (_RNDRINE): the PC version reads the operands and does nothing
    case 0x0d:
      ExpressionEval(thread);
      ExpressionEval(thread);
      break;
    case 0x0f:
      ExpressionEval(thread);
      ExpressionEval(thread);
      ExpressionEval(thread);
      break;
    case 0x28:
      FUN_004757a0();
      break;
    case 0x29:
      FUN_00475810();
      break;
    case 0x2a:
      FUN_004751c0(ExpressionEval(thread));
      break;
    case 0x2b:
      FUN_004750d0(ExpressionEval(thread));
      break;
    case 0x2c:
      FUN_00475080(ExpressionEval(thread));
      break;
    case 0x2d:
      FUN_00475160(ExpressionEval(thread));
      break;
    case 0x2e: {
      const int a = ExpressionEval(thread);
      const int b = ExpressionEval(thread);
      const int c = ExpressionEval(thread);
      FUN_00473560(a, b, c);
    } break;
    case 0x2f:
      FUN_00474fb0();
      break;
    case 0x30:
      FUN_00475000(ExpressionEval(thread));
      break;
    case 0x31: {
      const int a = ExpressionEval(thread);
      const int b = ExpressionEval(thread);
      FUN_004745e0(a, b);
    } break;
    case 0x32:
      *reinterpret_cast<int*>(DAT_02ee7660 + 0x67fc) = FUN_00470110(U16(thread));
      break;
    default:  // 05..09, 0E, 10..27, 33..: nothing (read no operands)
      break;
  }
}

}  // namespace Phone
}  // namespace SG0
}  // namespace Impacto
