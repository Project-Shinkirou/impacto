#pragma once

#include "../../../spritesheet.h"
#include "../../../ui/buttonprompt.h"

namespace Impacto {
namespace Profile {
namespace CC {
namespace BacklogMenu {

void Configure();

inline Sprite BacklogHeaderSprite;
inline glm::vec2 BacklogHeaderPosition;

inline UI::ButtonPrompt BacklogControlsSprite;
inline glm::vec2 BacklogControlsPosition;

inline SpriteSheet BacklogMaskSheet;
// BacklogMask is optional: without it the entries are drawn unmasked (games whose backlog panel has no mask
// picture of the screen size)
inline bool HasBacklogMask = true;

inline float FadeInDirectDuration;
inline float FadeOutDirectDuration;

}  // namespace BacklogMenu
}  // namespace CC
}  // namespace Profile
}  // namespace Impacto