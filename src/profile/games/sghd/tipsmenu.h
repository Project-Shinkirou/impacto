#pragma once

#include "../../../spritesheet.h"
#include "../../../util.h"

// TIPS screen of the STEINS;GATE (Steam, 2016) generation of the MAGES. PC engine (with SGHD::TipsSystem): a list of
// categories, the tips of one category with letter headers, and the chosen tip on the right. Positions, sizes, colours
// and string numbers come from the profile (taken from the original Game.exe, see the sg-pc profile).
namespace Impacto {
namespace Profile {
namespace SGHD {
namespace TipsMenu {

// list (left)
inline float RowY = 0.0f;       // first row
inline float RowHeight = 0.0f;  // row pitch
inline int VisibleRows = 27;
inline float FontSize = 0.0f;
inline float ShadowOffset = 0.0f;
inline float CategoryX = 0.0f;
inline float HeaderX = 0.0f;
inline float NumberRightX = 0.0f;  // the number ends here, the separator starts here
inline float NameX = 0.0f;
inline float NameMaxWidth = 0.0f;
inline uint32_t TextColor = 0xffffff;
inline uint32_t EmptyCategoryColor = 0x2222ff;
inline uint32_t UnreadColor = 0x44dd66;
inline uint32_t LockedColor = 0x777777;
inline RectF RowArea{};  // x / width of the rows (cursor bar, hit areas); Y / Height: bar offset and height
inline Sprite Highlight;
inline Sprite HeaderBar;
inline glm::vec2 HeaderBarOffset{};  // from (0, row y)
inline Sprite NewMark;
inline float NewMarkX = 0.0f;
inline Sprite Knob;
inline glm::vec2 ListKnobPosition{};  // top of the track
inline float ListKnobRange = 0.0f;

// chosen tip (right)
inline glm::vec2 NumberLabelPosition{};
inline glm::vec2 NumberPosition{};
inline float NumberFontSize = 0.0f;
inline float TitleRightX = 0.0f;
inline float TitleY = 0.0f;
inline float TitleFontSize = 0.0f;
inline float SubtitleY = 0.0f;
inline float SubtitleFontSize = 0.0f;
inline uint32_t SubtitleColor = 0x33ffff;
inline glm::vec2 LabelPosition{};
inline float LabelFontSize = 0.0f;
inline float LabelMaxWidth = 0.0f;
inline uint32_t LabelColor = 0x99ffcc;
inline glm::vec2 ContentPosition{};
inline RectF ContentClip{};
inline float ContentPageHeight = 0.0f;  // visible height, also the page step
inline float ContentGap = 0.0f;         // after every content string
inline float ContentScrollStep = 0.0f;  // per frame while a scroll key is held
inline glm::vec2 ContentKnobPosition{};
inline float ContentKnobRange = 0.0f;

inline Sprite Guide;
inline glm::vec2 GuidePosition{};

// strings of the script's string table TextTableId
inline int TextTableId = 2;
inline int CategoryNameString = 20;  // + category
inline int LockedString = 7;         // shown for tips not found yet
inline int NumberString = 8;         // "No." in the panel; from its third character the separator in the list
inline int ExtraHeaderString = 18;   // + 0 NEW, + 1 UNREAD (headers of the two extra lists)

// script variables: last shown tip (99999 none), list to open in (1 = tips of the tip's category)
inline int ShownTipVar = 2316;
inline int OpenModeVar = 2317;

void Configure();

}  // namespace TipsMenu
}  // namespace SGHD
}  // namespace Profile
}  // namespace Impacto
