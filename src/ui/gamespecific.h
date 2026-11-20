#pragma once
namespace Impacto {
namespace UI {
namespace GameSpecific {
void Init();
void NonGameplayUpdate(float dt);
void Update(float dt);
// right after the pad input is read, before anything takes it (dialogue advance, menus)
void UpdateInput(float dt);
void RenderEarlyMain();
void RenderMain();
void RenderLayer(uint32_t layer);
void RenderCCButtonGuide();
void UpdateCCButtonGuide(float dt);

}  // namespace GameSpecific
}  // namespace UI
}  // namespace Impacto
