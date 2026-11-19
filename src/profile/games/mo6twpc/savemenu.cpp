#include "savemenu.h"
#include "../../profile_internal.h"
#include "../../../log.h"

#include "../../ui/savemenu.h"
#include "../../../game.h"
#include "../../../ui/ui.h"
#include "../../../games/mo6twpc/savemenu.h"

namespace Impacto {
namespace Profile {
namespace MO6TWPC {
namespace SaveMenu {

void Configure() {
  SaveMenuBackgroundSprite =
      EnsureGetMember<Sprite>("SaveMenuBackgroundSprite");

  QuickLoadBackgroundSprite =
      TryGetMember<Sprite>("QuickLoadBackgroundSprite");
  LoadBackgroundSprite = TryGetMember<Sprite>("LoadBackgroundSprite");
  SaveBackgroundSprite = TryGetMember<Sprite>("SaveBackgroundSprite");

  QuickLoadTextSprite = EnsureGetMember<Sprite>("QuickLoadTextSprite");
  LoadTextSprite = EnsureGetMember<Sprite>("LoadTextSprite");
  SaveTextSprite = EnsureGetMember<Sprite>("SaveTextSprite");
  MenuTitleTextPos = EnsureGetMember<glm::vec2>("MenuTitleTextPos");

  QuickLoadEntrySprite = EnsureGetMember<Sprite>("QuickLoadEntrySprite");
  QuickLoadEntryHighlightedSprite =
      EnsureGetMember<Sprite>("QuickLoadEntryHighlightedSprite");
  SaveEntrySprite = EnsureGetMember<Sprite>("SaveEntrySprite");
  SaveEntryHighlightedSprite =
      EnsureGetMember<Sprite>("SaveEntryHighlightedSprite");
  LoadEntrySprite = EnsureGetMember<Sprite>("LoadEntrySprite");
  LoadEntryHighlightedSprite =
      EnsureGetMember<Sprite>("LoadEntryHighlightedSprite");

  PrevButtonSprite = EnsureGetMember<Sprite>("PrevButtonSprite");
  PrevButtonHighlightedSprite =
      EnsureGetMember<Sprite>("PrevButtonHighlightedSprite");
  NextButtonSprite = EnsureGetMember<Sprite>("NextButtonSprite");
  NextButtonHighlightedSprite =
      EnsureGetMember<Sprite>("NextButtonHighlightedSprite");
  LockIconSprite = EnsureGetMember<Sprite>("LockIconSprite");

  TryGetMember<int>("EntriesPerRow", EntriesPerRow);
  TryGetMember<int>("RowsPerPage", RowsPerPage);
  EntriesPerPage = EntriesPerRow * RowsPerPage;
  EntryStartX = EnsureGetMember<float>("EntryStartX");
  EntryXPadding = EnsureGetMember<float>("EntryXPadding");
  EntryStartY = EnsureGetMember<float>("EntryStartY");
  EntryYPadding = EnsureGetMember<float>("EntryYPadding");

  PrevButtonPosition = EnsureGetMember<glm::vec2>("PrevButtonPosition");
  NextButtonPosition = EnsureGetMember<glm::vec2>("NextButtonPosition");
  PageTextCentre = EnsureGetMember<glm::vec2>("PageTextCentre");

  ThumbnailOffset = EnsureGetMember<glm::vec2>("ThumbnailOffset");
  ThumbnailSize = EnsureGetMember<glm::vec2>("ThumbnailSize");
  LockIconOffset = EnsureGetMember<glm::vec2>("LockIconOffset");
  NumberTextOffset = EnsureGetMember<glm::vec2>("NumberTextOffset");
  PlayTimeTextOffset = EnsureGetMember<glm::vec2>("PlayTimeTextOffset");
  DateTextOffset = EnsureGetMember<glm::vec2>("DateTextOffset");
  EntryFontSize = EnsureGetMember<float>("EntryFontSize");

  auto drawType = EnsureGetMember<Game::DrawComponentType>("DrawType");

  UI::SaveMenuPtr = new UI::MO6TWPC::SaveMenu();
  UI::Menus[drawType].push_back(UI::SaveMenuPtr);
}

}  // namespace SaveMenu
}  // namespace MO6TWPC
}  // namespace Profile
}  // namespace Impacto
