#include "optionsmenu.h"
#include "../../profile_internal.h"
#include "../../../ui/ui.h"
#include "../../../game.h"
#include "../../../games/sghd/optionsmenu.h"

namespace Impacto {
namespace Profile {
namespace SGHD {
namespace OptionsMenu {

namespace {

RowType ParseType(const std::string& name) {
  if (name == "Slider") return RowType::Slider;
  if (name == "Choice") return RowType::Choice;
  if (name == "Radio") return RowType::Radio;
  if (name == "Voice") return RowType::Voice;
  return RowType::Toggle;
}

std::vector<glm::vec2> GetPositions(char const* name) {
  std::vector<glm::vec2> out;
  if (!TryPushMember(name)) return out;
  ForEachProfileArray([&](uint32_t) { out.push_back(EnsureGetArrayElement<glm::vec2>()); });
  Pop();
  return out;
}

Row ReadRow() {
  Row row;
  row.Type = ParseType(EnsureGetMember<std::string>("Type"));
  TryGetMember<std::string>("Setting", row.Setting);
  TryGetMember<int>("CharacterId", row.CharacterId);
  TryGetMember<RectF>("Underline", row.Underline);
  TryGetMember<RectF>("HitArea", row.HitArea);
  TryGetMember<glm::vec2>("Position", row.Position);
  TryGetMember<Sprite>("TrueSprite", row.TrueSprite);
  TryGetMember<Sprite>("FalseSprite", row.FalseSprite);
  TryGetMember<float>("KnobX", row.KnobX);
  TryGetMember<float>("KnobY", row.KnobY);
  TryGetMember<float>("KnobRange", row.KnobRange);
  TryGetMember<float>("Min", row.Min);
  TryGetMember<float>("Max", row.Max);
  TryGetMember<float>("Step", row.Step);
  TryGetMember<RectF>("DragArea", row.DragArea);
  TryGetMember<float>("DragInset", row.DragInset);
  TryGetMember<Sprite>("Sprite", row.Sprite_);
  row.Positions = GetPositions("Positions");
  TryGetMember<int>("FixedValue", row.FixedValue);
  TryGetMember<Sprite>("CursorSprite", row.CursorSprite);
  TryGetMember<glm::vec2>("CursorPosition", row.CursorPosition);
  TryGetMember<Sprite>("OnSprite", row.OnSprite);
  TryGetMember<glm::vec2>("OnPosition", row.OnPosition);
  TryGetMember<RectF>("ToggleArea", row.ToggleArea);
  return row;
}

}  // namespace

void Configure() {
  BackgroundSprite = EnsureGetMember<Sprite>("BackgroundSprite");
  UnderlineSprite = EnsureGetMember<Sprite>("UnderlineSprite");
  KnobSprite = EnsureGetMember<Sprite>("KnobSprite");
  TabCheckSprite = EnsureGetMember<Sprite>("TabCheckSprite");
  TryGetMember<float>("PageSlideFrames", PageSlideFrames);
  TryGetMember<float>("PageSlideDistance", PageSlideDistance);

  Pages.clear();
  EnsurePushMemberOfType("Pages", LUA_TTABLE);
  ForEachProfileArray([&](uint32_t) {
    Page page;
    page.Paper = EnsureGetMember<Sprite>("PaperSprite");
    page.PaperPosition = EnsureGetMember<glm::vec2>("PaperPosition");
    page.Guide = EnsureGetMember<Sprite>("GuideSprite");
    page.GuidePosition = EnsureGetMember<glm::vec2>("GuidePosition");
    EnsurePushMemberOfType("Rows", LUA_TTABLE);
    ForEachProfileArray([&](uint32_t) { page.Rows.push_back(ReadRow()); });
    Pop();
    Pages.push_back(std::move(page));
  });
  Pop();

  Tabs.clear();
  EnsurePushMemberOfType("Tabs", LUA_TTABLE);
  ForEachProfileArray([&](uint32_t) {
    Tab tab;
    tab.Normal = EnsureGetMember<Sprite>("Sprite");
    tab.Highlighted = EnsureGetMember<Sprite>("HighlightedSprite");
    tab.Position = EnsureGetMember<glm::vec2>("Position");
    tab.CheckPosition = EnsureGetMember<glm::vec2>("CheckPosition");
    tab.HitArea = EnsureGetMember<RectF>("HitArea");
    Tabs.push_back(tab);
  });
  Pop();

  auto drawType = EnsureGetMember<Game::DrawComponentType>("DrawType");
  UI::OptionsMenuPtr = new UI::SGHD::OptionsMenu();
  UI::Menus[drawType].push_back(UI::OptionsMenuPtr);
}

}  // namespace OptionsMenu
}  // namespace SGHD
}  // namespace Profile
}  // namespace Impacto
