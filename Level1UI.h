#pragma once
#include <array>
#include <memory>
#include "UI.h"
#include "UIComponent.h"
#include "Level1Data.h"

class Level1UI : public UI {
public:
    void Init() override;
    void Update() override;

    std::unique_ptr<UIComponent>* GetUIComponents() override;
    size_t GetUIComponentCount() const override;
    std::unique_ptr<UIComponent>* GetPanelComponents() override;
    size_t GetPanelComponentCount() const override;
private:
    std::array<std::unique_ptr<UIComponent>, LEVEL1_UI_COUNT> uiComponents{};
    std::array<std::unique_ptr<UIComponent>, PANELLV1_UI_COUNT> panelComponents{};
};