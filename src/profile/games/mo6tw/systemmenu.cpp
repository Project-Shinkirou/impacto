#include "systemmenu.h"
#include "../../profile_internal.h"
#include "../../../log.h"

#include "../../ui/systemmenu.h"
#include "../../../game.h"
#include "../../../ui/ui.h"
#include "../../../games/mo6tw/systemmenu.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {
namespace SystemMenu {

void Configure() {
  MenuEntriesHighlightedSprite =
      EnsureGetMember<Sprite>("MenuEntriesHighlightedSprite");
  SystemMenuBackgroundSprite =
      EnsureGetMember<Sprite>("SystemMenuBackgroundSprite");
  MenuEntriesTargetWidth = EnsureGetMember<float>("MenuEntriesTargetWidth");
  SystemMenuX = EnsureGetMember<float>("SystemMenuX");
  SystemMenuY = EnsureGetMember<float>("SystemMenuY");
  if (TryPushMember("MenuEntriesLabelSprites")) {
    Pop();
    MenuEntriesLabelNum = Profile::SystemMenu::MenuEntriesNum;
    GetMemberArray<Sprite>(std::span(MenuEntriesLabelSprites, MenuEntriesLabelNum), "MenuEntriesLabelSprites");
  }
  TryGetMember<float>("MenuEntriesLabelX", MenuEntriesLabelX);
  TryGetMember<float>("MenuEntriesLabelRevealDuration", MenuEntriesLabelRevealDuration);
  TryGetMember<float>("SlideInDistance", SlideInDistance);
  TryGetMember<RectF>("MenuEntriesHoverBounds", MenuEntriesHoverBounds);

  auto drawType = EnsureGetMember<Game::DrawComponentType>("DrawType");

  UI::SystemMenuPtr = new UI::MO6TW::SystemMenu();
  UI::Menus[drawType].push_back(UI::SystemMenuPtr);
}

}  // namespace SystemMenu
}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto
