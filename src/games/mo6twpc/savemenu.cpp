#include "savemenu.h"

#include <algorithm>
#include <fmt/format.h>

#include "../../profile/ui/savemenu.h"
#include "../../profile/games/mo6twpc/savemenu.h"
#include "../../profile/dialogue.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../inputsystem.h"
#include "../../data/savesystem.h"
#include "../../vm/vm.h"
#include "../../vm/interface/input.h"

namespace Impacto {
namespace UI {
namespace MO6TWPC {

using namespace Impacto::Profile::SaveMenu;
using namespace Impacto::Profile::MO6TWPC::SaveMenu;
using namespace Impacto::Profile::ScriptVars;

namespace {

int MaxPages() { return SaveSystem::MaxSaveEntries / EntriesPerPage; }

std::vector<ProcessedTextGlyph> LayoutText(const std::string& str,
                                           glm::vec2 pos, float size,
                                           TextAlignment alignment) {
  return TextLayoutPlainString(str, *Profile::Dialogue::DialogueFont, size,
                               Profile::Dialogue::ColorTable[0], 1.0f, pos,
                               alignment);
}

class SaveEntryButton : public Widgets::Button {
 public:
  SaveEntryButton(int id, Sprite const& norm, Sprite const& focused,
                  glm::vec2 pos)
      : Widgets::Button(id, norm, focused, Sprite(), pos) {
    DisabledSprite = norm;
  }

  void Render() override {
    Renderer->DrawSprite(HasFocus ? FocusedSprite : NormalSprite,
                         glm::vec2(Bounds.X, Bounds.Y), Tint);
    if (Active) {
      Renderer->DrawSprite(
          *Thumbnail,
          RectF(Bounds.X + ThumbnailOffset.x, Bounds.Y + ThumbnailOffset.y,
                ThumbnailSize.x, ThumbnailSize.y),
          Tint);
      if (Locked) {
        Renderer->DrawSprite(
            LockIconSprite,
            glm::vec2(Bounds.X + LockIconOffset.x, Bounds.Y + LockIconOffset.y),
            Tint);
      }
      Profile::Dialogue::DialogueFont->DrawProcessedText(
          PlayTime, Tint.a, Fonts::RendererOutlineMode::Full);
      Profile::Dialogue::DialogueFont->DrawProcessedText(
          Date, Tint.a, Fonts::RendererOutlineMode::Full);
    }
    Profile::Dialogue::DialogueFont->DrawProcessedText(
        Number, Tint.a, Fonts::RendererOutlineMode::Full);
  }

  void Describe(SaveSystem::SaveType type, int id) {
    glm::vec2 origin(Bounds.X, Bounds.Y);
    Active = SaveSystem::GetSaveStatus(type, id) != 0;
    if (!Active) {
      Number = LayoutText(fmt::format("No.{:02d}  NO DATA", id + 1),
                          origin + NumberTextOffset, EntryFontSize,
                          TextAlignment::Left);
      return;
    }
    Number = LayoutText(fmt::format("No.{:02d}", id + 1),
                        origin + NumberTextOffset, EntryFontSize,
                        TextAlignment::Left);
    Thumbnail = &SaveSystem::GetSaveThumbnail(type, id);
    Locked = SaveSystem::GetSaveFlags(type, id) & SaveSystem::WriteProtect;
    const uint32_t t = SaveSystem::GetSavePlayTime(type, id);
    PlayTime = LayoutText(
        fmt::format("{:02d}:{:02d}:{:02d}", t / 3600, t / 60 % 60, t % 60),
        origin + PlayTimeTextOffset, EntryFontSize, TextAlignment::Left);
    const tm& d = SaveSystem::GetSaveDate(type, id);
    Date = LayoutText(fmt::format("{:04d}/{:02d}/{:02d} {:02d}:{:02d}",
                                  d.tm_year + 1900, d.tm_mon + 1, d.tm_mday,
                                  d.tm_hour, d.tm_min),
                      origin + DateTextOffset, EntryFontSize,
                      TextAlignment::Left);
  }

 private:
  bool Active = false;
  bool Locked = false;
  Sprite* Thumbnail = nullptr;
  std::vector<ProcessedTextGlyph> Number;
  std::vector<ProcessedTextGlyph> PlayTime;
  std::vector<ProcessedTextGlyph> Date;
};

// The menu is opened by two script flows: the title menu (Load / Continue /
// Quick Load) fades it in through SW_FILEALPHA, the in-game system menu
// through the CC style submenu variables (SW_SYSSUBMENUNO 0 = quick load,
// 3 = save, 4 = load; SW_SYSSUBMENUALPHA ramps 0 -> 256, see _startup.scx
// labels 299 and 339).
int MenuAlpha() {
  if (ScrWork[SW_FILEALPHA] != 0) return ScrWork[SW_FILEALPHA];
  const int no = ScrWork[SW_SYSSUBMENUNO];
  if (no == 0 || no == 3 || no == 4) return ScrWork[SW_SYSSUBMENUALPHA];
  return 0;
}

SaveSystem::SaveType TypeOf(std::optional<SaveMenuPageType> page) {
  return page == SaveMenuPageType::QuickLoad ? SaveSystem::SaveType::Quick
                                             : SaveSystem::SaveType::Full;
}

}  // namespace

void SaveMenu::MenuButtonOnClick(Widgets::Button* target) {
  target->Hovered = false;
  const SaveSystem::SaveType saveType = TypeOf(ActiveMenuType);
  const int slot = target->Id;
  const uint8_t status = SaveSystem::GetSaveStatus(saveType, slot);
  // An empty slot cannot be loaded. It must not count as a handled click, or
  // the OK press would still reach the script, which then confirms the slot
  // that was selected last.
  if (status == 0 && ActiveMenuType != SaveMenuPageType::Save) return;
  EntryClicked = true;

  ScrWork[SW_SAVEFILENO] = slot;
  ScrWork[SW_SAVEFILETYPE] = static_cast<int>(saveType);
  // 0 = empty, 1 = used, 2 = write protected (the script shows a message)
  const bool protectedSlot =
      (SaveSystem::GetSaveFlags(saveType, slot) & SaveSystem::WriteProtect) &&
      ActiveMenuType == SaveMenuPageType::Save;
  ScrWork[SW_SAVEFILESTATUS] = protectedSlot ? 2 : status;
  ChoiceMade = true;
}

SaveMenu::SaveMenu() : UI::SaveMenu() {
  FadeAnimation.Direction = AnimationDirection::In;
  FadeAnimation.LoopMode = AnimationLoopMode::Stop;
  FadeAnimation.DurationIn = FadeInDuration;
  FadeAnimation.DurationOut = FadeOutDuration;
}

void SaveMenu::ChangePage(int delta) {
  const int page =
      std::clamp(static_cast<int>(ActivePage) + delta, 0, MaxPages() - 1);
  if (page == ActivePage) return;
  ActivePage = static_cast<uint8_t>(page);
  Rebuild();
}

void SaveMenu::Rebuild() {
  if (!ActiveMenuType) return;
  Widgets::Group* old = MainItems;

  const SaveSystem::SaveType saveType = TypeOf(ActiveMenuType);
  Sprite entrySprite, entryHSprite;
  switch (*ActiveMenuType) {
    case SaveMenuPageType::QuickLoad:
      entrySprite = QuickLoadEntrySprite;
      entryHSprite = QuickLoadEntryHighlightedSprite;
      break;
    case SaveMenuPageType::Save:
      entrySprite = SaveEntrySprite;
      entryHSprite = SaveEntryHighlightedSprite;
      break;
    case SaveMenuPageType::Load:
      entrySprite = LoadEntrySprite;
      entryHSprite = LoadEntryHighlightedSprite;
      break;
  }

  MainItems = new Widgets::Group(this);
  MainItems->WrapFocus = false;
  auto onClick = [this](auto* btn) { return MenuButtonOnClick(btn); };

  std::vector<std::vector<SaveEntryButton*>> grid(
      RowsPerPage, std::vector<SaveEntryButton*>(EntriesPerRow));
  for (int i = 0; i < RowsPerPage; i++) {
    for (int j = 0; j < EntriesPerRow; j++) {
      const int slot = ActivePage * EntriesPerPage + i * EntriesPerRow + j;
      auto* button = new SaveEntryButton(
          slot, entrySprite, entryHSprite,
          glm::vec2(EntryStartX + j * EntryXPadding,
                    EntryStartY + i * EntryYPadding));
      button->OnClickHandler = onClick;
      button->Describe(saveType, slot);
      if (j == EntriesPerRow - 1) {
        MainItems->Add(button, FDIR_RIGHT);
      } else {
        MainItems->Add(button);
      }
      grid[i][j] = button;
    }
  }
  for (int j = 0; j < EntriesPerRow; j++) {
    for (int i = 0; i < RowsPerPage - 1; i++) {
      grid[i][j]->SetFocus(grid[i + 1][j], FDIR_DOWN);
      grid[i + 1][j]->SetFocus(grid[i][j], FDIR_UP);
    }
  }

  Sprite nullSprite;
  nullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);
  auto* prev =
      new Widgets::Button(-1, PrevButtonSprite, PrevButtonHighlightedSprite,
                          nullSprite, PrevButtonPosition);
  auto* next =
      new Widgets::Button(-2, NextButtonSprite, NextButtonHighlightedSprite,
                          nullSprite, NextButtonPosition);
  prev->OnClickHandler = [this](auto* btn) {
    btn->Hovered = false;
    PendingPageDelta = -1;
  };
  next->OnClickHandler = [this](auto* btn) {
    btn->Hovered = false;
    PendingPageDelta = 1;
  };
  MainItems->Add(prev);
  MainItems->Add(next);

  // Centred by hand: TextAlignment::Center does not centre on the position
  const std::string pageStr = fmt::format("{} / {}", ActivePage + 1, MaxPages());
  PageText = LayoutText(pageStr, glm::vec2(0.0f), EntryFontSize + 4,
                        TextAlignment::Left);
  PageText = LayoutText(
      pageStr, PageTextCentre - glm::vec2(GetTextWidth(PageText) / 2.0f, 0.0f),
      EntryFontSize + 4, TextAlignment::Left);

  MainItems->Show();
  CurrentlyFocusedElement = grid[0][0];
  grid[0][0]->HasFocus = true;
  delete old;
}

void SaveMenu::Show() {
  if (State != Shown) {
    ActivePage = 0;
    PendingPageDelta = 0;
    delete MainItems;
    MainItems = nullptr;
    CurrentlyFocusedElement = nullptr;
    Rebuild();

    State = Showing;
    FadeAnimation.StartIn();
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
  }
}

void SaveMenu::Hide() {
  if (State != Hidden) {
    State = Hiding;
    FadeAnimation.StartOut();
    if (MainItems) MainItems->Hide();
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;
  }
}

void SaveMenu::Update(float dt) {
  UpdateInput(dt);

  FadeAnimation.Update(dt);
  const int alpha = MenuAlpha();
  if (alpha < 256 && State == Shown) {
    Hide();
  } else if (alpha == 256 && State == Hidden) {
    Show();
  }

  if (alpha == 256 && FadeAnimation.IsIn())
    State = Shown;
  else if (alpha == 0 && FadeAnimation.IsOut())
    State = Hidden;

  EntryClicked = false;
  if (State == Shown && IsFocused && MainItems) {
    MainItems->Update(dt);
    MainItems->UpdateInput(dt);

    // The widgets are done with this frame's input: now it is safe to replace
    // them
    if (PendingPageDelta != 0) {
      const int delta = PendingPageDelta;
      PendingPageDelta = 0;
      ChangePage(delta);
    }

    // The script confirms the selected slot on any OK press (ControlOnJump),
    // so a tap that is not on a slot entry (empty space, PREV/NEXT) must not
    // reach it: it would act on the slot that was selected last (same idea as
    // the guard in the CC system menu).
    using namespace Impacto::Vm::Interface;
    if ((Input::CurrentInputDevice == Input::Device::Mouse ||
         Input::CurrentInputDevice == Input::Device::Touch) &&
        (PADinputMouseWentDown & PAD1A) && !EntryClicked) {
      PADinputMouseWentDown &= ~PAD1A;
      PADinputButtonWentDown &= ~PAD1A;
    }
  }
}

void SaveMenu::Render() {
  if (State == Hidden || !ActiveMenuType || !MainItems) return;
  glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);
  switch (*ActiveMenuType) {
    case SaveMenuPageType::QuickLoad:
      Renderer->DrawSprite(
          QuickLoadBackgroundSprite.value_or(SaveMenuBackgroundSprite),
          glm::vec2(0.0f), col);
      Renderer->DrawSprite(QuickLoadTextSprite, MenuTitleTextPos, col);
      break;
    case SaveMenuPageType::Save:
      Renderer->DrawSprite(
          SaveBackgroundSprite.value_or(SaveMenuBackgroundSprite),
          glm::vec2(0.0f), col);
      Renderer->DrawSprite(SaveTextSprite, MenuTitleTextPos, col);
      break;
    case SaveMenuPageType::Load:
      Renderer->DrawSprite(
          LoadBackgroundSprite.value_or(SaveMenuBackgroundSprite),
          glm::vec2(0.0f), col);
      Renderer->DrawSprite(LoadTextSprite, MenuTitleTextPos, col);
      break;
  }
  MainItems->Tint = col;
  MainItems->Render();
  Profile::Dialogue::DialogueFont->DrawProcessedText(
      PageText, col.a, Fonts::RendererOutlineMode::Full);
}

}  // namespace MO6TWPC
}  // namespace UI
}  // namespace Impacto
