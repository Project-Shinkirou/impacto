#pragma once

#include <optional>
#include <vector>
#include "../../ui/menu.h"
#include "../../ui/widgets/group.h"
#include "../../ui/widgets/button.h"

namespace Impacto {
namespace UI {
namespace MO6TW {

class SystemMenu : public Menu {
 public:
  SystemMenu();

  void Show() override;
  void Hide() override;
  void Update(float dt) override;
  void Render() override;

  void MenuButtonOnClick(Widgets::Button* target);

 private:
  Widgets::Group* MainItems;
  Animation FadeAnimation;
  std::optional<int> LastFocusedButtonId;
  std::vector<float> LabelProgress;  // 0..1 per entry (sliding labels)
  float AppliedSlide = 0.0f;
  float SlideOffset() const;
};

}  // namespace MO6TW
}  // namespace UI
}  // namespace Impacto