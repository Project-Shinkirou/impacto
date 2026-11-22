#pragma once

#include <array>

#include <vector>

#include <span>
#include "thread.h"
#include "../io/vfs.h"
#include <magic_enum/magic_enum.hpp>

#define VmInstruction(name) void name(Sc3VmThread* thread, float dt)

namespace Impacto {
namespace Vm {

enum class InstructionSet : int {
  RNE,
  Darling,
  CHLCC,
  MO6TW,
  MO7,
  Dash,
  CC,
  SGPS3,
  MO8,
  CHN,
  LCCSwitch,
  MO6TWPC,
  SGHD,
  SG0,
};
using InstructionProc = auto (*)(Sc3VmThread* thread, float dt) -> void;

int constexpr MaxLoadedScripts = 16;
int constexpr MaxThreads = 100;
int constexpr MaxThreadGroups = 12;

uint32_t ScriptGetLabelSize(uint32_t scriptBufferId, uint32_t labelNum);
uint32_t ScriptGetLabelAddress(uint32_t scriptBufferId, uint32_t labelNum);
uint32_t ScriptGetStrAddress(uint32_t scriptBufferId, uint32_t strNum);

BufferOffsetContext ScriptGetTextTableStrAddress(uint32_t textTableId,
                                                 uint32_t strNum);
uint32_t ScriptGetRetAddress(uint32_t scriptBufferId, uint32_t retNum);
uint32_t MsbGetStrAddress(uint32_t scriptBufferId, uint32_t mesNum);

void Init();
void Update(float dt);

bool LoadScript(uint32_t bufferId, uint32_t scriptId);
bool LoadMsb(uint32_t bufferId, uint32_t fileId);

Sc3VmThread* CreateThread(uint32_t groupId);
void ControlThreadGroup(ThreadGroupControlType controlType, uint32_t groupId);
void DestroyThread(Sc3VmThread* thread);
void RunThread(Sc3VmThread* thread, float dt);

// The whole thread state of the VM, for the debug tools (snapshots, rewind): the pool with its links as indices
// (-1 for none), the thread groups and which script each buffer holds.
struct VmState {
  struct Thread {
    Sc3VmThread Data;  // its link pointers are not used
    int Previous, Next, NextFree;
  };
  std::vector<Thread> Pool;
  std::array<int, MaxThreadGroups> Heads{}, Tails{};
  std::array<uint32_t, MaxThreadGroups> Counts{}, States{};
  int NextFree = -1;
  std::array<int, MaxLoadedScripts> ScriptIds{};  // -1: the buffer is empty
};
void SaveVmState(VmState& out);
// reloads the scripts whose buffer held another one
void RestoreVmState(const VmState& in);

inline std::span<uint8_t> ScriptBuffers[MaxLoadedScripts];
inline std::span<uint8_t> MsbBuffers[MaxLoadedScripts];

inline Io::FileMeta LoadedScriptMetas[MaxLoadedScripts];

inline Sc3VmThread ThreadPool[MaxThreads];  // Main thread pool where all the
                                            // thread objects are stored

inline bool BlockCurrentScriptThread;
inline uint32_t SwitchValue;  // Used in InstSwitch and InstCase

struct TextTableEntry {
  uint8_t scriptBufferId;
  uint32_t labelAdr;
};

inline TextTableEntry TextTable[16];

#ifndef IMPACTO_DISABLE_IMGUI
inline uint32_t DebugThreadId = std::numeric_limits<uint32_t>::max();
inline bool DebuggerBreak = false;
inline bool DebuggerStepRequest = false;
inline bool DebuggerContinueRequest = false;
inline bool DebuggerAlwaysBlock = false;
inline std::map<int, std::pair<uint32_t, uint32_t>> DebuggerBreakpoints;
#endif

}  // namespace Vm
}  // namespace Impacto