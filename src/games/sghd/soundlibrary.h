#pragma once

// SOUND LIBRARY of STEINS;GATE (Steam), see soundlibrary.cpp.

namespace Impacto {
namespace SGHD {
namespace SoundLibrary {

void Init();    // 10:1D type 0 (0x436b30)
void Update();  // 10:1D type 1 (0x436c70)
void Render();  // 0x4374f0, while GlobalVars[2148] is 10

}  // namespace SoundLibrary
}  // namespace SGHD
}  // namespace Impacto
