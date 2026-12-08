#include "sysmesbox.h"
#include "../../profile_internal.h"

#include "../../../ui/ui.h"
#include "../../../games/sghd/sysmesbox.h"
#include "../../../game.h"

namespace Impacto {
namespace Profile {
namespace SGHD {
namespace SysMesBox {

void Configure() {
  BoxLeft = EnsureGetMember<Sprite>("BoxLeftSprite");
  BoxMiddle = EnsureGetMember<Sprite>("BoxMiddleSprite");
  BoxRight = EnsureGetMember<Sprite>("BoxRightSprite");
  TextFontSize = EnsureGetMember<float>("TextFontSize");
  TextLineHeight = EnsureGetMember<float>("TextLineHeight");
  BoxY = EnsureGetMember<float>("BoxY");
  BoxLeftX = EnsureGetMember<float>("BoxLeftX");
  BoxRightX = EnsureGetMember<float>("BoxRightX");
  MinWidth = EnsureGetMember<float>("MinWidth");
  ChoiceRightX = EnsureGetMember<float>("ChoiceRightX");
  ChoiceY = EnsureGetMember<float>("ChoiceY");
  ChoiceSpacing = EnsureGetMember<float>("ChoiceSpacing");
  ChoiceHitY = EnsureGetMember<float>("ChoiceHitY");
  ChoiceHitHeight = EnsureGetMember<float>("ChoiceHitHeight");
  Highlight = EnsureGetMember<Sprite>("HighlightSprite");
  HighlightY = EnsureGetMember<float>("HighlightY");
  HighlightHeight = EnsureGetMember<float>("HighlightHeight");
  TryGetMember<float>("ShadowOffset", ShadowOffset);
  TryGetMember<float>("GlobalDim", GlobalDim);

  auto drawType = EnsureGetMember<Game::DrawComponentType>("DrawType");
  UI::SysMesBox::DrawType = drawType;
  UI::SysMesBox::Factory = []() -> UI::SysMesBox* { return new UI::SGHD::SysMesBox(); };
}

}  // namespace SysMesBox
}  // namespace SGHD
}  // namespace Profile
}  // namespace Impacto
