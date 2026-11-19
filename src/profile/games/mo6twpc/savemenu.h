#pragma once

#include <optional>

#include "../../../spritesheet.h"

namespace Impacto {
namespace Profile {
namespace MO6TWPC {
namespace SaveMenu {

int constexpr EntriesPerRow = 2;
int constexpr RowsPerPage = 3;
int constexpr EntriesPerPage = EntriesPerRow * RowsPerPage;

inline Sprite SaveMenuBackgroundSprite;
// Games whose save, load and quick load screens are separate pictures (STEINS;GATE)
// set these; the others use SaveMenuBackgroundSprite for all three.
inline std::optional<Sprite> QuickLoadBackgroundSprite;
inline std::optional<Sprite> LoadBackgroundSprite;
inline std::optional<Sprite> SaveBackgroundSprite;

inline Sprite QuickLoadTextSprite;
inline Sprite LoadTextSprite;
inline Sprite SaveTextSprite;
inline glm::vec2 MenuTitleTextPos;

inline Sprite QuickLoadEntrySprite;
inline Sprite QuickLoadEntryHighlightedSprite;
inline Sprite SaveEntrySprite;
inline Sprite SaveEntryHighlightedSprite;
inline Sprite LoadEntrySprite;
inline Sprite LoadEntryHighlightedSprite;

inline Sprite PrevButtonSprite;
inline Sprite PrevButtonHighlightedSprite;
inline Sprite NextButtonSprite;
inline Sprite NextButtonHighlightedSprite;
inline Sprite LockIconSprite;

inline float EntryStartX;
inline float EntryXPadding;
inline float EntryStartY;
inline float EntryYPadding;

inline glm::vec2 PrevButtonPosition;
inline glm::vec2 NextButtonPosition;
// Centre of the "page / pages" text
inline glm::vec2 PageTextCentre;

// Offsets inside an entry sprite
inline glm::vec2 ThumbnailOffset;
inline glm::vec2 ThumbnailSize;
inline glm::vec2 LockIconOffset;
inline glm::vec2 NumberTextOffset;
inline glm::vec2 PlayTimeTextOffset;
inline glm::vec2 DateTextOffset;
inline float EntryFontSize;

void Configure();

}  // namespace SaveMenu
}  // namespace MO6TWPC
}  // namespace Profile
}  // namespace Impacto
