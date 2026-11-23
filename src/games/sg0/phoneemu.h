#pragma once
// Support for the translated STEINS;GATE 0 phone (phonecode.cpp, generated from the Ghidra decompile of Game.exe):
// the globals of the original live at their addresses in emulated memory, and the functions of Game.exe the phone
// calls keep their names (FUN_00xxxxxx) with an engine implementation in phoneshim.cpp.
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <type_traits>
#include <utility>
#include <deque>
#include <vector>

#include "../../mem.h"

namespace Impacto {
namespace SG0 {
namespace Sg0Emu {

namespace Types {
typedef uint8_t undefined;
typedef uint8_t undefined1;
typedef uint16_t undefined2;
typedef uint32_t undefined4;
typedef uint64_t undefined8;
typedef uint8_t byte;
typedef uint16_t ushort;
typedef uint32_t uint;
typedef long double float10;
typedef uint64_t ulonglong;
typedef int64_t longlong;
// Ghidra's carry of a 32 bit addition
// Ghidra's concatenation of two bytes
inline uint16_t CONCAT11(uint8_t hi, uint8_t lo) { return (uint16_t)(hi << 8 | lo); }
inline bool CARRY4(uint32_t a, uint32_t b) { return (uint64_t)a + b > 0xffffffffu; }
}  // namespace Types

struct RdataChunk {
  uint32_t Address;
  uint8_t Bytes[16];
};

// Address of the original global in emulated memory (read only data of Game.exe, .data, the phone's and the input
// globals). ScrWork is not emulated: DAT_02ee7660 is the engine's ScrWork.
uint8_t* At(uint32_t address);
// address of a label / of string strNo in script buffer `buffer`
const uint8_t* LabelPtr(uint32_t buffer, uint32_t label);
// 0x42fb00 on a script string (phoneshim.cpp)
const uint8_t* EvalAt(const uint8_t* p, void* out);
const uint8_t* StrPtr(uint32_t buffer, uint32_t strNo);
void Reset();

// A pointer stored in the original's tables (PTR_DAT_...): a 32 bit address of emulated memory
struct EmuPtr {
  uint32_t A;
  template <typename T>
  explicit operator T*() const {
    return A ? reinterpret_cast<T*>(At(A)) : nullptr;
  }
  bool operator==(const void* p) const { return p == nullptr ? A == 0 : (const void*)At(A) == p; }
  bool operator!=(const void* p) const { return !(*this == p); }
  // Ghidra types these tables undefined *: arithmetic in bytes
  EmuPtr operator+(intptr_t n) const { return EmuPtr{(uint32_t)(A + n)}; }
  EmuPtr operator-(intptr_t n) const { return EmuPtr{(uint32_t)(A - n)}; }
};

// A global of the original that holds a pointer (32 bit there): any pointer type in and out
struct AnyPtr {
  void* P = nullptr;
  template <typename T>
  operator T*() const {
    return static_cast<T*>(P);
  }
  template <typename T>
  AnyPtr& operator=(T* p) {
    P = (void*)p;
    return *this;
  }
  template <typename T>
  bool operator==(T* p) const {
    return P == (const void*)p;
  }
  template <typename T>
  bool operator!=(T* p) const {
    return P != (const void*)p;
  }
};
// the pointer globals at address (tables of up to 4096)
AnyPtr* PtrSlot(uint32_t address);
// a pointer global of one type, which the original also sets to 0 / 1 as a flag
template <typename T>
struct PtrVar {
  T* P = nullptr;
  template <typename U>
  PtrVar& operator=(U* p) {
    P = (T*)p;
    return *this;
  }
  PtrVar& operator=(int v) {
    P = (T*)(intptr_t)v;
    return *this;
  }
  operator T*() const { return P; }
  T& operator*() const { return *P; }
  T* operator+(intptr_t n) const { return P + n; }
  T* operator-(intptr_t n) const { return P - n; }
  bool operator==(int v) const { return P == (T*)(intptr_t)v; }
  bool operator!=(int v) const { return P != (T*)(intptr_t)v; }
  template <typename U>
  bool operator==(U* p) const {
    return (const void*)P == (const void*)p;
  }
};
template <typename T>
PtrVar<T>* TypedSlot(uint32_t address) {
  static std::deque<std::pair<uint32_t, PtrVar<T>>> slots;
  for (auto& s : slots)
    if (s.first == address) return &s.second;
  slots.emplace_back(address, PtrVar<T>{});
  return &slots.back().second;
}
// a script string handle (FUN_0047f1f0) as the pointer of its text
const uint8_t* HandlePtr(uint32_t handle);

// A call argument of the original: integer, float or pointer. Ghidra prints float immediates as their bit pattern,
// so an integer passed where the original takes a float is read as float bits.
// float bits of a 32 bit value (Ghidra types float parameters undefined4)
inline float Fl(uint32_t bits) {
  float f;
  std::memcpy(&f, &bits, 4);
  return f;
}

struct Arg {
  uint64_t Raw = 0;
  double F = 0;
  enum Kind : uint8_t { Int, Float, Ptr } K = Int;
  Arg(int v) : Raw((uint32_t)v) {}
  Arg(unsigned v) : Raw(v) {}
  Arg(long v) : Raw((uint32_t)v) {}
  Arg(unsigned long v) : Raw(v) {}
  Arg(long long v) : Raw((uint64_t)v) {}
  Arg(unsigned long long v) : Raw(v) {}
  Arg(char v) : Raw((uint8_t)v) {}
  Arg(unsigned char v) : Raw(v) {}
  Arg(short v) : Raw((uint16_t)v) {}
  Arg(unsigned short v) : Raw(v) {}
  Arg(bool v) : Raw(v) {}
  Arg(float v) : F(v), K(Float) {}
  Arg(double v) : F(v), K(Float) {}
  Arg(long double v) : F((double)v), K(Float) {}
  template <typename T>
  Arg(T* p) : Raw((uint64_t)(uintptr_t)p), K(Ptr) {}
  int I() const { return K == Float ? (int)F : (int)(uint32_t)Raw; }
  uint32_t U() const { return K == Float ? (uint32_t)(int64_t)F : (uint32_t)Raw; }
  float Fl() const {
    if (K == Float) return (float)F;
    uint32_t bits = (uint32_t)Raw;
    float f;
    std::memcpy(&f, &bits, 4);
    return f;
  }
  template <typename T>
  T* P() const {
    return reinterpret_cast<T*>((uintptr_t)Raw);
  }
};

// An argument of a call between translated functions: converts to whatever the parameter is (Ghidra types the
// parameters of the callee and the arguments of the caller independently: char buffers for uint *, ...).
struct Cv {
  uintptr_t V;
  double F;
  bool IsFloat;
  bool IsInt = false;
  template <typename T>
    requires std::is_pointer_v<std::remove_reference_t<T>> || std::is_array_v<std::remove_reference_t<T>>
  Cv(T&& p) : V((uintptr_t)p), F(0), IsFloat(false) {}
  template <typename T>
    requires std::is_integral_v<std::remove_cvref_t<T>> || std::is_enum_v<std::remove_cvref_t<T>>
  Cv(T v) : V((uintptr_t)(intptr_t)v), F((double)(intptr_t)v), IsFloat(false), IsInt(true) {}
  template <typename T>
    requires std::is_floating_point_v<T>
  Cv(T f) : V((uintptr_t)(intptr_t)f), F((double)f), IsFloat(true) {}
  template <typename T>
  operator T*() const {
    // an integer into a pointer parameter: a script string handle (FUN_0047f1f0) where the original passed the
    // address of the text
    const uint32_t hi = (uint32_t)((uint64_t)V >> 32);
    if (IsInt && (V & 0x80000000u) && (hi == 0 || hi == 0xffffffffu))
      return reinterpret_cast<T*>(const_cast<uint8_t*>(HandlePtr((uint32_t)V)));
    return reinterpret_cast<T*>(V);
  }
  // a float into an integer parameter: the callee typed it undefined4 and reads the float bits
  template <typename T>
    requires std::is_integral_v<T>
  operator T() const {
    if (IsFloat && sizeof(T) == 4) {
      const float f = (float)F;
      uint32_t bits;
      std::memcpy(&bits, &f, 4);
      return (T)bits;
    }
    return (T)V;
  }
  operator float() const { return (float)F; }
  operator double() const { return F; }
};

}  // namespace Sg0Emu

namespace PhoneCode {
using Sg0Emu::Arg;
using Sg0Emu::Cv;
using namespace Sg0Emu::Types;

extern const Sg0Emu::RdataChunk RdataChunks[];
extern const size_t RdataChunkCount;

// The engine's ScrWork plays the original's script work area (int array at DAT_02ee7660).
#define DAT_02ee7660 ((uintptr_t)Impacto::ScrWork.data())
// The original's TIPS bits (0x400 bytes, 3 per tip) are the engine save system's (MO6TWPC::SaveSystem::TipsBits).
uint8_t* TipsBits();
#define DAT_02ee7188 ((uintptr_t)PhoneCode::TipsBits())
// ... and its CG flags (0x2ee71a4: a byte per CG; MO6TWPC::SaveSystem::EvBytes)
uint8_t* EvBytes();
#define DAT_02ee71a4 ((uintptr_t)PhoneCode::EvBytes())
// ... and its BGM flags (0x2ee7120: a byte per track; MO6TWPC::SaveSystem::BgmBytes)
uint8_t* BgmBytes();

// Game.exe functions the phone calls (phoneshim.cpp). Floats are passed as Arg (Ghidra prints float immediates as
// their bit pattern); coordinates of the sprite functions are in 1920x1080 units, those of the text in 1280x720.
// The engine's input of this frame into the original's input globals (pad masks, mouse buttons, wheel)
void BridgeInput();
// hand ported (phonerine.cpp): the RINE conversation reader reads the script bytes itself
void FUN_00476d50();
void FUN_00477040();
// Steam achievement (0x477b20): nothing to unlock here
void FUN_00477b20(Arg);
void FUN_00446e90(Arg);  // clear the render target
bool FUN_00446ef0(Arg group, Arg index, Arg mode);  // is the mouse over the hit area (as of the last frame)
void FUN_00446f60(Arg x, Arg y, Arg w, Arg h, Arg group, Arg index);  // hit area for the next frame
void FUN_004489f0(Arg slot, Arg vertices, Arg triangles, Arg mode);  // triangle list (x y z w r g b a u v)
void FUN_00448d40(Arg x, Arg y, Arg w, Arg h, Arg color, Arg alpha, Arg = 0);
void FUN_0044b5a0(Arg target);  // render target (8: the screen)
void FUN_0044c0b0(Arg slot, Arg maskSlot, Arg sx, Arg sy, Arg w, Arg h, Arg mx, Arg my, Arg dx, Arg dy, Arg color,
                  Arg alpha, Arg mode, Arg progress, Arg range);
void FUN_0044cba0(Arg slot, Arg sx, Arg sy, Arg w, Arg h, Arg dx, Arg dy, Arg color, Arg alpha, Arg mode = 1);
void FUN_0044f270(Arg slot, Arg sx, Arg sy, Arg w, Arg h, Arg x0, Arg y0, Arg x1, Arg y1, Arg color, Arg alpha,
                  Arg mode);
int FUN_0045d840(Arg maxWidth, Arg str, Arg size);   // line count
int FUN_0045d9d0(Arg width, Arg str, Arg size);      // line count, *width: in max width, out width of the last line
void FUN_00461220(Arg font, Arg x, Arg y, Arg maxWidth, Arg str, Arg skipLines, Arg lines, Arg color, Arg size,
                  Arg alpha, Arg draw);
void FUN_00462f30(Arg font, Arg x, Arg y, Arg maxWidth, Arg str, Arg maxGlyphs, Arg color, Arg size, Arg alpha);
int FUN_004643a0(Arg str, Arg maxGlyphs, Arg size);  // width of a line
char FUN_0046b010(Arg key);
void FUN_0046b320();
void FUN_0046b4a0();
uint32_t FUN_0047f170(Arg buffer, Arg label, Arg = 0, Arg = 0);  // offset of a label in its script buffer
uint32_t FUN_0047f1f0(Arg buffer, Arg str);  // handle of a script string (the original: its address)
int FUN_00490e60();  // language (0 JP, 1 EN, 2 ZHC, 3 ZHT)
int FUN_004919d0(Arg flag, Arg = 0);  // (a second argument in a few calls: stack junk)
void FUN_00491b90(Arg flag, Arg value);
void FUN_004c65a0(Arg, Arg);
void FUN_004d3170(Arg dst, Arg src, Arg n);  // memcpy
// the system menu (sysmenu.cpp)
int FUN_00479090();
void FUN_0044b390();
void FUN_0044b3a0();
void FUN_0044b3b0();
void FUN_00489c20(Arg = 0);
void FUN_00489c30(Arg = 0);
void FUN_00451810(Arg);

void FUN_004906f0();  // config.cpp
void FUN_0045c1b0();
void FUN_00456f70();
// the save menu (savemenu.cpp) and the text / sprite helpers it needs (phoneshim.cpp)
int FUN_00479360(Arg type, Arg i);
uint FUN_00479100(Arg type, Arg i);
ushort* FUN_00479330(Arg type, Arg i);
bool FUN_00479150(Arg type, Arg a, Arg b);
void FUN_0047a380(Arg type, Arg i, Arg locked);
uint32_t FUN_004645a0(Arg t, Arg n);
// 0x4b1280: window pixels per design pixel (1 here); 0x4b1770: the mouse capture of a scroll bar drag
inline float FUN_004b1280() { return 1.0f; }
inline float FUN_004b1270() { return 1.0f; }  // 0x2efc1e8: the same horizontally
// 0x449780 / 0x4497e0: the width / height of surface n in design units (0 when nothing is loaded)
int FUN_00449780(Arg surface);
int FUN_004497e0(Arg surface);
inline void FUN_004b1770(Arg) {}
[[noreturn]] inline void ___report_rangecheckfailure() { std::abort(); }
void FUN_00448e00();
void FUN_00449180(Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg);
void FUN_0044cee0(Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg = 0);
int FUN_004644a0(Arg str, Arg maxGlyphs, Arg size = 0x1a);  // width of a line, table 0x5c9b58
void FUN_00477b50(Arg, Arg = 0, Arg = 0);  // achievements: nothing here
int FUN_00464b90(Arg, Arg, Arg, Arg, Arg, Arg, Arg);
void FUN_0044cda0(Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg, Arg);
void FUN_00448e10();
void FUN_00448fa0(Arg = 0);
void FUN_004d2bf0(Arg dst, Arg src, Arg n);
int FID_conflict___itoa_s(Arg value, Arg buf, Arg size, Arg radix);
int _strcat_s(Arg dst, Arg size, Arg src);
int _strcpy_s(Arg dst, Arg size, Arg src);
// the movie of the movie library: position / length (0x42f0a0 / 0x42ebb0, 0x7fffffff: none), its frame (0x42ef20)
uint32_t FUN_0042f0a0();
uint32_t FUN_0042ebb0();
void FUN_0042ef20(Arg color, Arg alpha);
// 0x487a30: audio channel n plays; 0x42f970: a random number below n
bool FUN_00487a30(Arg channel);
int FUN_0042f970(Arg n);
void FUN_00448fc0(Arg font, Arg sx, Arg sy, Arg sw, Arg sh, Arg x0, Arg y0, Arg x1, Arg y1, Arg color, Arg alpha);
void FUN_0044dd00(Arg slot, Arg sx, Arg sy, Arg w, Arg h, Arg dx, Arg dy, Arg color, Arg alpha, Arg mode, Arg angle,
                  Arg scale);

}  // namespace PhoneCode
}  // namespace SG0
}  // namespace Impacto
