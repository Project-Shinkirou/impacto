#pragma once

// CG LIBRARY of STEINS;GATE (Steam), see cglibrary.cpp.

namespace Impacto {
namespace SGHD {
namespace CgLibrary {

void Init();    // 10:1F type 0 (0x415e90)
void Update();  // 10:1F type 1 (0x4168f0)
void Render();  // 0x415dc0, while GlobalVars[2148] is 8

}  // namespace CgLibrary
}  // namespace SGHD
}  // namespace Impacto
