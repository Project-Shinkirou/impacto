#include "gamespecific.h"
#include "../profile_internal.h"
#include "../../ui/ui.h"

#include "../games/chlcc/delusiontrigger.h"
#include "../games/cclcc/delusiontrigger.h"
#include "../games/cclcc/yesnotrigger.h"
#include "../games/cclcc/mapsystem.h"
#include "../../games/sg0/phone.h"

namespace Impacto {
namespace Profile {
namespace GameSpecific {

using namespace Impacto::UI;

void Configure() {
  if (!TryPushMember("GameSpecific")) return;
  AssertIs(LUA_TTABLE);
  GameSpecificType = EnsureGetMember<UI::GameSpecificType>("Type");
  // STEINS;GATE 0: the language of the data (argument of launcher.exe: 0 JP, 1 EN, 2 ZHC, 3 ZHT)
  if (GameSpecificType == GameSpecificType::SG0) TryGetMember<int>("Language", SG0::Phone::Language);

  // Get common gamespecific UI elements
  if (GameSpecificType == GameSpecificType::CCLCC) {
    UIButtonGuideSprites =
        EnsureGetMember<std::vector<UI::ButtonPrompt>>("UIButtonGuideSprites");
    UIButtonGuideEndDisp = EnsureGetMember<RectF>("UIButtonGuideEndDisp");
  }
  if (GameSpecificType == GameSpecificType::CHLCC) {
    MonitorScanline = EnsureGetMember<Sprite>("MonitorScanline");
    EyecatchStar = EnsureGetMember<Sprite>("EyecatchStar");
    ButterflySprites = EnsureGetMember<std::vector<Sprite>>("ButterflySprites");
    ButterflyFrameCount = EnsureGetMember<uint8_t>("ButterflyFrameCount");
    ButterflyFlapFrameDuration =
        EnsureGetMember<float>("ButterflyFlapFrameDuration");
    ButterflyFadeDuration = EnsureGetMember<float>("ButterflyFadeDuration");

    BubbleSpriteSmall = EnsureGetMember<Sprite>("BubbleSpriteSmall");
    BubbleSpriteBig = EnsureGetMember<Sprite>("BubbleSpriteBig");
    BubbleFadeDuration = EnsureGetMember<float>("BubbleFadeDuration");
  }

  Pop();

  switch (GameSpecificType) {
    case GameSpecificType::CHLCC:
      CHLCC::DelusionTrigger::Configure();
      break;
    case GameSpecificType::CC:
      break;
    case GameSpecificType::CCLCC:
      CCLCC::MapSystem::Configure();
      CCLCC::YesNoTrigger::Configure();
      CCLCC::DelusionTrigger::Configure();
      break;
    case GameSpecificType::RNE:
      break;
    case GameSpecificType::Dash:
      break;
    case GameSpecificType::SGHD:
    case GameSpecificType::SG0:
      break;
    case GameSpecificType::None:
      break;
  }
}

}  // namespace GameSpecific
}  // namespace Profile
}  // namespace Impacto