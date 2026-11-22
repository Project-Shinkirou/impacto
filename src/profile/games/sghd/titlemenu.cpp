#include "titlemenu.h"
#include "../../profile_internal.h"
#include "../../../ui/ui.h"
#include "../../../game.h"
#include "../../../games/sghd/titlemenu.h"

namespace Impacto {
namespace Profile {
namespace SGHD {
namespace TitleMenu {

void Configure() {
  BackgroundSprite = EnsureGetMember<Sprite>("BackgroundSprite");
  int variant = 0;
  TryGetMember<int>("Variant", variant);
  TitleVariant = (Variant)variant;
  HasGuide = TryGetMember<Sprite>("GuideSprite", GuideSprite);
  if (HasGuide) GuidePosition = EnsureGetMember<glm::vec2>("GuidePosition");
  TryGetMember<float>("PressToStartBlinkFrames", PressToStartBlinkFrames);
  MenuPosition = EnsureGetMember<glm::vec2>("MenuPosition");
  MenuSpacing = EnsureGetMember<float>("MenuSpacing");
  TryGetMember<float>("MenuSlideDistance", MenuSlideDistance);
  TryGetMember<glm::vec2>("MenuHitSize", MenuHitSize);
  MenuHitAreas.clear();
  if (MenuHitSize.x <= 0.0f) MenuHitAreas = EnsureGetMember<std::vector<RectF>>("MenuHitAreas");
  MenuEntryIds = EnsureGetMember<std::vector<int>>("MenuEntryIds");
  MenuEntryFlags.clear();
  TryGetMember<std::vector<int>>("MenuEntryFlags", MenuEntryFlags);
  HasMenuMask = TryPushMember("MenuMask");
  if (HasMenuMask) {
    MenuMaskSprite = EnsureGetMember<Sprite>("Sprite");
    MenuMaskPosition = EnsureGetMember<glm::vec2>("Position");
    Pop();
  }
  TryGetMember<int>("SubAnimation", SubAnimation);
  TryGetMember<float>("SubFadeStartFrames", SubFadeStartFrames);
  HasSubPointer = TryPushMember("SubPointer");
  if (HasSubPointer) {
    SubPointerSprite = EnsureGetMember<Sprite>("Sprite");
    SubPointerPosition = EnsureGetMember<glm::vec2>("Position");
    SubPointerDistance = EnsureGetMember<float>("Distance");
    Pop();
  }
  if (TryPushMember("SubWipe")) {
    SubWipeArea = EnsureGetMember<RectF>("Area");
    SubWipeDistance = EnsureGetMember<float>("Distance");
    Pop();
  }
  TryGetMember<float>("FlickerShowChance", FlickerShowChance);
  FlickerDotPositions.clear();
  FlickerDotCounts.clear();
  if (TryPushMember("FlickerDots")) {
    FlickerDotSprite = EnsureGetMember<Sprite>("Sprite");
    FlickerDotPositions = EnsureGetMember<std::vector<glm::vec2>>("Positions");
    FlickerDotCounts = EnsureGetMember<std::vector<int>>("Counts");
    Pop();
  }
  LogoFrames.clear();
  if (TryPushMember("Logo")) {
    LogoFrames = EnsureGetMember<std::vector<Sprite>>("Frames");
    LogoPosition = EnsureGetMember<glm::vec2>("Position");
    TryGetMember<float>("FrameTicks", LogoFrameTicks);
    HasLogoText = TryGetMember<Sprite>("TextSprite", LogoTextSprite);
    if (HasLogoText) LogoTextPosition = EnsureGetMember<glm::vec2>("TextPosition");
    Pop();
  }
  TryGetMember<float>("SubOpenFrames", SubOpenFrames);
  TryGetMember<float>("SubSlideDistance", SubSlideDistance);
  TryGetMember<float>("DecideFrames", DecideFrames);
  TryGetMember<int>("DecideBlinkFrames", DecideBlinkFrames);

  FlickerItems.clear();
  if (TryPushMember("FlickerItems")) {
    ForEachProfileArray([&](uint32_t) {
      FlickerItem item;
      item.Sprite_ = EnsureGetMember<Sprite>("Sprite");
      item.Position = EnsureGetMember<glm::vec2>("Position");
      TryGetMember<bool>("Random", item.Random);
      FlickerItems.push_back(item);
    });
    Pop();
  }
  if (TryPushMember("FlickerBar")) {
    FlickerBarSprite = EnsureGetMember<Sprite>("Sprite");
    FlickerBarPosition = EnsureGetMember<glm::vec2>("Position");
    FlickerBarWidths = EnsureGetMember<std::vector<float>>("Widths");
    Pop();
  }

  SubLists.clear();
  EnsurePushMemberOfType("SubLists", LUA_TTABLE);
  ForEachProfileArray([&](uint32_t) {
    SubList list;
    list.Entry = EnsureGetMember<int>("Entry");
    TryGetMember<int>("IfFlag", list.IfFlag);
    TryGetMember<int>("IfNotFlag", list.IfNotFlag);
    list.Bracket = EnsureGetMember<Sprite>("BracketSprite");
    list.BracketPosition = EnsureGetMember<glm::vec2>("BracketPosition");
    EnsurePushMemberOfType("Items", LUA_TTABLE);
    ForEachProfileArray([&](uint32_t) {
      SubItem item;
      item.Normal = EnsureGetMember<Sprite>("Sprite");
      item.Highlighted = EnsureGetMember<Sprite>("HighlightedSprite");
      item.Position = EnsureGetMember<glm::vec2>("Position");
      item.HitArea = EnsureGetMember<RectF>("HitArea");
      item.Id = EnsureGetMember<int>("Id");
      list.Items.push_back(item);
    });
    Pop();
    SubLists.push_back(std::move(list));
  });
  Pop();

  auto drawType = EnsureGetMember<Game::DrawComponentType>("DrawType");
  UI::TitleMenuPtr = new UI::SGHD::TitleMenu();
  UI::Menus[drawType].push_back(UI::TitleMenuPtr);
}

}  // namespace TitleMenu
}  // namespace SGHD
}  // namespace Profile
}  // namespace Impacto
