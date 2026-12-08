#pragma once

#include "../../ui/menu.h"
#include "../../ui/savemenu.h"
#include "../../ui/widgets/group.h"
#include "../../ui/widgets/button.h"

namespace Impacto {
namespace UI {
namespace MO6TWPC {

// Save/load/quick load menu of the PC release of Memories Off 6 T-Wave: six
// entries per page (2 x 3), PREV/NEXT buttons, thumbnails and dates.
class SaveMenu : public UI::SaveMenu {
 public:
  SaveMenu();

  void Show();
  void Hide();
  void Update(float dt);
  void Render();

  void RefreshCurrentEntryInfo() { Rebuild(); }

  void MenuButtonOnClick(Widgets::Button* target);

 private:
  void Rebuild();
  void ChangePage(int delta);

  Widgets::Group* MainItems = nullptr;
  // A slot entry that the script can act on was clicked in this frame
  bool EntryClicked = false;
  // PREV/NEXT only record the page change: rebuilding the menu frees the
  // widgets, including the one whose click handler is still running, so it is
  // applied in Update() once the widgets have finished their input handling.
  int PendingPageDelta = 0;
  Animation FadeAnimation;
  std::vector<ProcessedTextGlyph> PageText;
};

}  // namespace MO6TWPC
}  // namespace UI
}  // namespace Impacto
