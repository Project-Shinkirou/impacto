#pragma once

#include <vector>

#include "../../ui/tipsmenu.h"
#include "../../text/tipspage.h"
#include "tipssystem.h"

namespace Impacto {
namespace UI {
namespace SGHD {

// TIPS screen of the STEINS;GATE (Steam) engine generation, as the original Game.exe draws and handles it (draw
// 0x43e440, init 0x43f050, main 0x43f720): shown while the script's submenu is TIPS (SW_SYSSUBMENUNO 2); first the
// categories (plus NEW and UNREAD), then the tips of a category with letter headers; the chosen tip is shown on the
// right with its content scrolled by pages. Back in the tips list returns to the categories; in the categories it
// is left to the script, which closes the screen.
class TipsMenu : public UI::TipsMenu {
 public:
  void Init() override;
  void Show() override;
  void Hide() override;
  void Update(float dt) override;
  void UpdateInput(float dt) override;
  void Render() override;

 private:
  Impacto::SGHD::TipsSystem* Data() const;
  float Alpha() const;
  int Count(int category) const;
  int Entry(int category, int index) const;
  bool IsTip(int entry) const { return entry >= 0 && entry < Impacto::SGHD::TipsSystem::LetterHeader; }
  void OpenCategory(int category);
  void MoveRow(int direction);
  void KeepRowVisible();
  void ShowTip(int tip);
  void ScrollContent(float delta);
  int RowAt(glm::vec2 pos) const;

  void DrawLine(const std::vector<ProcessedTextGlyph>& glyphs, float alpha) const;
  std::vector<ProcessedTextGlyph> Layout(const uint8_t* str, float size, uint32_t color, glm::vec2 pos) const;
  std::vector<ProcessedTextGlyph> TableString(int index, float size, uint32_t color, glm::vec2 pos,
                                              int skipChars = 0) const;
  std::vector<ProcessedTextGlyph> TipString(int tip, int index, float size, uint32_t color, glm::vec2 pos) const;
  std::vector<ProcessedTextGlyph> Number(int value, float size, uint32_t color, glm::vec2 pos) const;

  bool InTips = false;  // false: categories, true: tips of Category
  int Category = -1;    // cursor in the categories / category of the tips list
  int Row = -1;         // cursor in the tips list (absolute index), -1 none
  int Scroll = 0;       // first visible row of the tips list
  int ShownTip = -1;
  std::vector<TipsPage> Pages;
  float ContentHeight = 0.0f;
  float ContentScroll = 0.0f;
  std::vector<bool> NewAtOpen;     // per tip: still new when the screen opened (NEW mark)
  std::vector<bool> CategoryNew;   // per category: has such a tip
  glm::vec2 LastPointer{-1.0f};
};

}  // namespace SGHD
}  // namespace UI
}  // namespace Impacto
