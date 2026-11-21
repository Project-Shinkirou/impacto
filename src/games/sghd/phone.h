#pragma once

#include <cstdint>

namespace Impacto {
namespace Vm {
struct Sc3VmThread;
}

namespace SGHD {
// The phone of STEINS;GATE (Steam): mails, address book, ringtones, wallpapers and the phone trigger (answering a
// mail by picking one of the underlined words of its text). Translated from the original Game.exe routines; the
// addresses in the comments are those of the Steam release. The scripts drive the phone through instruction 10:37
// and through script variables 6800..6861 (mode GlobalVars[6802], open counter GlobalVars[6801], selections ...),
// so the logic below keeps working on the same variables.
namespace Phone {

// Instruction 10:37 (0x467f60).
void Instruction(Vm::Sc3VmThread* thread);

// Instruction 10:38 (0x4683e0): text pages of attachments, mouse scrolling of script driven mails.
void Instruction1038(Vm::Sc3VmThread* thread);

// Once per frame, outside the scripts (0x459a30 in the main loop 0x428d50): opens / closes the phone.
void Update(float dt);

// 10:3F 13 / 14: the scene's mouse areas are on / off (group 0 of the original, 0x435000 / 0x434fd0).
void SetSceneMouse(bool on);

// 10:3A (0x41a140): the dates of a time leap; flag 2472 stays up while their counter runs (0x41a960)
void TimeLeapStart(const int (&v)[6]);

// 0x434d40, the phone part: a click on the small phone at the top left asks to open the phone (flag 2363)
void UpdateSceneMouse();

// over all layers: the small phone at the top left (0x45a9a0)
void RenderMain();

// Drawn on the layer GlobalVars[6842] (0x428790).
void RenderLayer(int layer);

// New game (0x45c240).
void Reset();

// The phone keeps a 500 byte bit field (mail states, registered contacts) in every save, next to the script flags.
constexpr int SaveDataSize = 500;
uint8_t* SaveData();
// After the bit field was loaded (0x44d8a0).
void AfterLoad();

}  // namespace Phone
}  // namespace SGHD
}  // namespace Impacto
