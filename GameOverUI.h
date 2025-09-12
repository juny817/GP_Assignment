#pragma once
#include <array>
#include <memory>
#include "UI.h"
#include "UIComponent.h"
#include "GameOverData.h"

class GameOverUI : public UI {
public:
    void Init() override;
    void Update() override;

    std::unique_ptr<UIComponent>* GetUIComponents() override;
    size_t GetUIComponentCount() const override;
    std::unique_ptr<UIComponent>* GetPanelComponents() override;
    size_t GetPanelComponentCount() const override;

private:
    std::array<std::unique_ptr<UIComponent>, GAMEOVER_UI_COUNT> uiComponents{};
};
