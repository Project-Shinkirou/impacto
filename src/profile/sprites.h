#pragma once

#include "../spritesheet.h"
#include "../util.h"
#include <ankerl/unordered_dense.h>

namespace Impacto {
namespace Profile {

inline ankerl::unordered_dense::map<std::string, SpriteSheet, string_hash,
                                    std::equal_to<>>
    SpriteSheets;
inline ankerl::unordered_dense::map<std::string, Sprite, string_hash,
                                    std::equal_to<>>
    Sprites;

// Cells of a font sheet whose ink sits in the middle of the cell (keyed by the
// sheet's texture): a font drawn from that sheet gives them the full em width.
// Filled for sheets with a CentredInkProbe, see LoadSpritesheets.
inline ankerl::unordered_dense::map<uint32_t, std::vector<int>> CentredInkCells;

void LoadSpritesheets();

}  // namespace Profile
}  // namespace Impacto