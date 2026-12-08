#include "systemmenu.h"

#include <algorithm>

#include "../../profile/ui/systemmenu.h"
#include "../../profile/games/mo6tw/systemmenu.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../inputsystem.h"
#include "../../ui/widgets/button.h"

namespace Impacto {
namespace UI {
namespace MO6TW {

using namespace Impacto::Profile::SystemMenu;
using namespace Impacto::Profile::MO6TW::SystemMenu;
using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::UI::Widgets;

void SystemMenu::MenuButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  ScrWork[SW_SYSMENUCNO] = target->Id;
  ChoiceMade = true;
}

SystemMenu::SystemMenu() {
  MainItems = new Widgets::Group(this);

  auto onClick = [this](auto* btn) { return MenuButtonOnClick(btn); };

  for (int i = 0; i < MenuEntriesNum; i++) {
    // A profile may give every entry its own focused sprite (an icon that
    // lights up and a label that appears, e.g. STEINS;GATE): then the hover
    // area has to cover both sprites, not just the normal one.
    const bool hasFocusedSprites = MenuEntriesHNum >= MenuEntriesNum;
    const Sprite& focusedSprite =
        hasFocusedSprites ? MenuEntriesHSprites[i] : MenuEntriesSprites[i];
    const glm::vec2 pos(*MenuEntriesX,
                        *MenuEntriesFirstY + (*MenuEntriesYPadding * i));
    RectF hoverBounds{};
    if (MenuEntriesHoverBounds.Width > 0.0f) {
      hoverBounds = MenuEntriesHoverBounds;
      hoverBounds.Translate(pos);
    } else if (hasFocusedSprites) {
      hoverBounds = RectF(pos.x, pos.y,
                          std::max(MenuEntriesSprites[i].ScaledWidth(),
                                   focusedSprite.ScaledWidth()),
                          std::max(MenuEntriesSprites[i].ScaledHeight(),
                                   focusedSprite.ScaledHeight()));
    }
    Button* menuButton =
        new Button(i, MenuEntriesSprites[i], focusedSprite,
                   MenuEntriesHighlightedSprite, pos, hoverBounds);

    menuButton->OnClickHandler = onClick;
    MainItems->Add(menuButton, FDIR_DOWN);
  }

  LabelProgress.assign(MenuEntriesLabelNum, 0.0f);

  FadeAnimation.Direction = AnimationDirection::In;
  FadeAnimation.LoopMode = AnimationLoopMode::Stop;
  FadeAnimation.DurationIn = FadeInDuration;
  FadeAnimation.DurationOut = FadeOutDuration;
}

void SystemMenu::Show() {
  if (State != Shown) {
    State = Showing;
    FadeAnimation.StartIn();
    MainItems->Show();
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
    if (LastFocusedButtonId && *LastFocusedButtonId < MenuEntriesNum) {
      CurrentlyFocusedElement = MainItems->Children[*LastFocusedButtonId];
      CurrentlyFocusedElement->HasFocus = true;
    }
  }
}
void SystemMenu::Hide() {
  if (State != Hidden) {
    if (CurrentlyFocusedElement) {
      auto* btn = static_cast<Widgets::Button*>(CurrentlyFocusedElement);
      if (btn) {
        LastFocusedButtonId = btn->Id;
      }
    }
    State = Hiding;
    FadeAnimation.StartOut();
    MainItems->Hide();
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;
  }
}

void SystemMenu::Update(float dt) {
  UpdateInput(dt);

  FadeAnimation.Update(dt);
  if (ScrWork[SW_SYSMENUALPHA] > 0 && State == Hidden) {
    Show();
  }
  if (ScrWork[SW_SYSMENUALPHA] < 256 && State == Shown) {
    Hide();
  }

  if (ScrWork[SW_SYSMENUALPHA] == 256 && FadeAnimation.IsIn())
    State = Shown;
  else if (ScrWork[SW_SYSMENUALPHA] == 0 && FadeAnimation.IsOut())
    State = Hidden;

  if (State == Shown && IsFocused) {
    MainItems->Update(dt);
    MainItems->UpdateInput(dt);
  }

  // Sliding labels: grow while the entry has focus, shrink otherwise.
  for (int i = 0; i < MenuEntriesLabelNum; i++) {
    const bool focused = State != Hidden && MainItems->Children[i]->HasFocus;
    const float step = MenuEntriesLabelRevealDuration > 0.0f ? dt / MenuEntriesLabelRevealDuration : 1.0f;
    LabelProgress[i] = std::clamp(LabelProgress[i] + (focused ? step : -step), 0.0f, 1.0f);
  }

  // Slide-in: move the entries with the menu.
  const float slide = SlideOffset();
  if (slide != AppliedSlide) {
    MainItems->Move(glm::vec2(slide - AppliedSlide, 0.0f));
    AppliedSlide = slide;
  }
}

float SystemMenu::SlideOffset() const {
  if (SlideInDistance == 0.0f) return 0.0f;
  const int alpha = std::clamp(ScrWork[SW_SYSMENUALPHA], 0, 256);
  return -SlideInDistance * (float)(256 - alpha) / 256.0f;
}

void SystemMenu::Render() {
  if (State != Hidden && ScrWork[SW_SYSMENUALPHA] > 0) {
    glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);
    const float slide = SlideOffset();
    // Labels first: they come out from behind the background.
    for (int i = 0; i < MenuEntriesLabelNum; i++) {
      if (LabelProgress[i] <= 0.0f) continue;
      Sprite label = MenuEntriesLabelSprites[i];
      const float w = label.Bounds.Width * LabelProgress[i];
      label.Bounds.X += label.Bounds.Width - w;
      label.Bounds.Width = w;
      Renderer->DrawSprite(label,
                           glm::vec2(MenuEntriesLabelX + slide,
                                     *MenuEntriesFirstY + *MenuEntriesYPadding * i),
                           col);
    }
    Renderer->DrawSprite(SystemMenuBackgroundSprite,
                         glm::vec2(SystemMenuX + slide, SystemMenuY), col);
    MainItems->Tint = col;
    MainItems->Render();
  }
}

}  // namespace MO6TW
}  // namespace UI
}  // namespace Impacto