#include "UI.h"
#include "Graphics.h"
#include "UIComponent.h"
#include "Text.h"
#include "Texture.h"
#include "Button.h"
#include "SquareSprite.h"
#include "Sprite.h"
#include <iostream>

void UI::Render() {
    auto uiComponents = GetUIComponents();

    for (size_t i = 0; i < GetUIComponentCount(); ++i) {
        if (uiComponents[i] && uiComponents[i]->isActive()) {
            auto t = uiComponents[i]->getText();
            auto brush = Graphics::GetFontBrush(t->GetFontType());
            if (brush) {
                
                if (t->GetFontType() == Graphics::FontType::Button) {
                    if (auto btn = dynamic_cast<Button*>(uiComponents[i].get())) {
                        auto sprite = btn->getSprite();
                        sprite->Render();
                    }
                }

                brush->DrawText(
                    Graphics::GetSpriteBrush(),
                    t->GetContent(),
                    t->GetLength(),
                    &t->GetRect(),
                    t->GetFormat(),
                    t->GetColor()
                );
            }
        }
    }
}

void UI::RenderPanel() {
    auto panelComponents = GetPanelComponents();

    for (size_t i = 0; i < GetPanelComponentCount(); ++i) {

        if (panelComponents[i] && panelComponents[i]->isActive()) {
            auto t = panelComponents[i]->getText();
            auto brush = Graphics::GetFontBrush(t->GetFontType());
            if (brush) {

                if (t->GetFontType() == Graphics::FontType::Button) {
                    if (auto btn = dynamic_cast<Button*>(panelComponents[i].get())) {
                        auto sprite = btn->getSprite();
                        sprite->Render();
                    }
                }
                brush->DrawText(
                    Graphics::GetSpriteBrush(),
                    t->GetContent(),
                    t->GetLength(),
                    &t->GetRect(),
                    t->GetFormat(),
                    t->GetColor()
                );
            }
        }
    }
}

