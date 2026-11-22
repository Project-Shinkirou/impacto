#pragma once

#include <vector>

#include "../../../spritesheet.h"
#include "../../../util.h"

// Title screen of the STEINS;GATE (Steam, 2016) generation of the MAGES. PC engine. Main entries, sub lists, the
// flickering decoration, the button guide, positions and timings are profile data (taken from the original Game.exe,
// see the sg-pc profile); the main entry sprites and "press start" come from the common title menu fields.
namespace Impacto {
namespace Profile {
namespace SGHD {
namespace TitleMenu {

struct FlickerItem {
  Sprite Sprite_;
  glm::vec2 Position{};
  bool Random = false;  // shown or hidden at random (re-chosen every 10..39 frames); otherwise always
};

struct SubItem {
  Sprite Normal;
  Sprite Highlighted;
  glm::vec2 Position{};  // when fully open
  RectF HitArea{};
  int Id = 0;  // SW_TITLECUR1 value
};

struct SubList {
  int Entry = 0;      // main entry that opens it
  int IfFlag = -1;    // used when this flag is set ...
  int IfNotFlag = -1;  // ... or not set (-1: no condition)
  Sprite Bracket;
  glm::vec2 BracketPosition{};  // when fully open
  std::vector<SubItem> Items;
};

inline Sprite BackgroundSprite;
inline std::vector<FlickerItem> FlickerItems;
inline Sprite FlickerBarSprite;  // drawn with one of FlickerBarWidths, chosen at random
inline glm::vec2 FlickerBarPosition{};
inline std::vector<float> FlickerBarWidths;
inline Sprite GuideSprite;
inline glm::vec2 GuidePosition{};

inline float PressToStartBlinkFrames = 64.0f;  // mode 1; mode 2 blinks with SW_TITLEDISPCT & 15
inline glm::vec2 MenuPosition{};               // first main entry when fully shown
inline float MenuSpacing = 0.0f;
inline float MenuSlideDistance = 0.0f;  // the entries come in from the right while the menu fades in
inline std::vector<RectF> MenuHitAreas;
inline std::vector<int> MenuEntryIds;  // SW_TITLECUR1 values (entries with a sub list open it instead)
inline std::vector<SubList> SubLists;
inline float SubOpenFrames = 32.0f;
inline float SubSlideDistance = 0.0f;  // sub lists come in from the right while they open
inline float DecideFrames = 64.0f;     // the chosen entry blinks this long before the script is told
inline int DecideBlinkFrames = 8;

// Behaviour of the original that the data cannot express. 0 = STEINS;GATE (Steam), the defaults above and below.
// 1 = STEINS;GATE 0 (Steam): mode 0 only blacks out its first frame; the decoration pieces are shown with chance
// FlickerShowChance at half alpha and fade out while the menu fades in, every frame, and FlickerDots replace the bar;
// sub lists open with SubAnimation 1; mode 5 shows the background and the logo only.
enum class Variant { SG = 0, SG0 = 1 };
inline Variant TitleVariant = Variant::SG;
inline bool HasGuide = true;  // GuideSprite is optional (S;G0 has no guide strip on the title)

inline std::vector<int> MenuEntryFlags;  // per entry: shown only while this flag is set, -1 always; the entries
                                         // below a hidden one move up and it cannot be chosen
inline glm::vec2 MenuHitSize{};          // > 0: hit areas are the shown entries at MenuPosition (MenuHitAreas unused)
inline bool HasMenuMask = false;         // drawn over the entries while they slide in (alpha < 256)
inline Sprite MenuMaskSprite;
inline glm::vec2 MenuMaskPosition{};

// SubAnimation 1 (S;G0): the pointer fades in and moves SubPointerDistance to the right over SubFadeStartFrames, then
// bracket and items fade in at their positions while the background over SubWipeArea is redrawn from
// SubWipeDistance * progress to its right edge (a wipe from left to right).
inline int SubAnimation = 0;
inline float SubFadeStartFrames = 8.0f;
inline bool HasSubPointer = false;
inline Sprite SubPointerSprite;
inline glm::vec2 SubPointerPosition{};  // when fully open
inline float SubPointerDistance = 0.0f;
inline RectF SubWipeArea{};
inline float SubWipeDistance = 0.0f;

inline float FlickerShowChance = 0.5f;
inline Sprite FlickerDotSprite;  // S;G0: 1, 2, 3 or none of FlickerDotPositions (the last ones first)
inline std::vector<glm::vec2> FlickerDotPositions;
inline std::vector<int> FlickerDotCounts;  // dot count per random choice

inline std::vector<Sprite> LogoFrames;  // animated logo, one frame every LogoFrameTicks frames, fading out with the menu
inline glm::vec2 LogoPosition{};
inline float LogoFrameTicks = 2.0f;
inline bool HasLogoText = false;
inline Sprite LogoTextSprite;
inline glm::vec2 LogoTextPosition{};

void Configure();

}  // namespace TitleMenu
}  // namespace SGHD
}  // namespace Profile
}  // namespace Impacto
