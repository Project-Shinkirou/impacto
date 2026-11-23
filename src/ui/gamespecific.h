#pragma once
namespace Impacto {
namespace UI {
namespace GameSpecific {
void Init();
void NonGameplayUpdate(float dt);
void Update(float dt);
// right after the pad input is read, before anything takes it (dialogue advance, menus)
void UpdateInput(float dt);
// a game screen owns the buttons (e.g. the STEINS;GATE phone): the scene must not also hide its text on them
bool SceneInputTaken();
void RenderEarlyMain();
void RenderMain();
void RenderLayer(uint32_t layer);
// after the message window (DrawComponentType::Text)
void RenderAfterText();
// the system menu layer of the game (DrawComponentType::SystemMenu), before its menus
void RenderSystemMenu(bool afterMenus);
// the system message layer of the game (DrawComponentType::SystemMessage), after the engine message boxes
void RenderSystemMessage();
void RenderCCButtonGuide();
void UpdateCCButtonGuide(float dt);

}  // namespace GameSpecific
}  // namespace UI
}  // namespace Impacto
