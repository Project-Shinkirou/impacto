#pragma once

// MOVIE LIBRARY of STEINS;GATE (Steam), see movielibrary.cpp.

namespace Impacto {
namespace SGHD {
namespace MovieLibrary {

void Init();    // 10:20 type 0 (0x436480)
void Update();  // 10:20 type 1 (0x436540)
void Render();  // 0x436170, while GlobalVars[2148] is 9

}  // namespace MovieLibrary
}  // namespace SGHD
}  // namespace Impacto
