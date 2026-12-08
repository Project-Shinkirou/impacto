#pragma once

#include "../../../spritesheet.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
namespace SystemMenu {

void Configure();

inline Sprite SystemMenuBackgroundSprite;
inline Sprite MenuEntriesHighlightedSprite;

inline float MenuEntriesTargetWidth;

// Optional, for menus like STEINS;GATE's (all absent = previous behaviour):
// one label per entry, drawn behind the background at MenuEntriesLabelX and revealed from the right edge of its
// sprite while the entry has focus (MenuEntriesLabelRevealDuration seconds for the full width);
inline Sprite MenuEntriesLabelSprites[64];
inline int MenuEntriesLabelNum = 0;
inline float MenuEntriesLabelX = 0.0f;
inline float MenuEntriesLabelRevealDuration = 0.0f;
// the whole menu slides in from the left by this distance while SW_SYSMENUALPHA rises from 0 to 256;
inline float SlideInDistance = 0.0f;
// hover / click area of an entry relative to its position (width 0 = derived from the sprites).
inline RectF MenuEntriesHoverBounds{};
inline float SystemMenuX;
inline float SystemMenuY;

}  // namespace SystemMenu
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto