#pragma once

// The flip clock of a time leap (Game.exe 0x41a140 / 0x41a960 / 0x418d60), see timeleap.cpp.

namespace Impacto {
namespace SGHD {
namespace TimeLeap {

// 10:3A: from date (MMDD), from time (hhmm), to date, to time, an unused value, the buffer of the texture
void Start(const int (&v)[6]);
// every frame: the counter advances while flag 2472 is up and lowers it when done
void Update();
// on the layer GlobalVars[6702], alpha GlobalVars[6703], scale GlobalVars[6704] / 65536
void Render();

}  // namespace TimeLeap
}  // namespace SGHD
}  // namespace Impacto
