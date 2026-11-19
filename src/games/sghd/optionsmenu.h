#pragma once

#include <array>
#include <vector>

#include "../../ui/optionsmenu.h"
#include "../../profile/games/sghd/optionsmenu.h"

namespace Impacto {
namespace UI {
namespace SGHD {

// Options (CONFIG) screen of the STEINS;GATE (Steam) engine generation. Layout, sprites, value ranges and steps
// come from the profile (taken from the original Game.exe); this class only reproduces the original behaviour:
// visible while the script shows submenu 5 (SW_SYSSUBMENUNO / SW_SYSSUBMENUALPHA), Back raises SF_SUBMENUEXIT, pages
// slide sideways, every page keeps its own cursor, sliders draw a half transparent knob at the value they had when
// the screen opened.
class OptionsMenu : public UI::OptionsMenu {
 public:
  OptionsMenu();

  void Show() override;
  void Hide() override;
  void Update(float dt) override;
  void UpdateInput(float dt) override;
  void Render() override;

 protected:
  void UpdateValues() override;
  void UpdateVisibility() override;

 private:
  using Row = Profile::SGHD::OptionsMenu::Row;

  float GetValue(const Row& row) const;
  void SetValue(const Row& row, float value);
  bool GetVoiceOn(const Row& row) const;
  void SetVoiceOn(const Row& row, bool on);

  void ChangePage(int target, int direction);
  void RenderPage(size_t page, float offsetX, float alpha);
  float KnobPosition(const Row& row, float value) const;

  int ScriptAlpha() const;

  std::vector<int> Cursor;                     // per page, -1 = none
  std::vector<std::vector<float>> OpenValues;  // per page / row: value when the screen opened
  int HoveredTab = -1;
  int TargetPage = 0;
  float SlideCounter = 0.0f;  // 0 = no slide; > 0 to the next page, < 0 to the previous one
  int DraggedRow = -1;
  glm::vec2 LastPointer{-1.0f, -1.0f};
};

}  // namespace SGHD
}  // namespace UI
}  // namespace Impacto
