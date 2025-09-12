#include "Game2UI.h"
#include "Label.h"
#include "Text.h"
#include "Graphics.h"
#include "Game.h"
#include <iostream>

void Game2UI::Init() {

	for (int i = 0; i < GAME2_UI_COUNT; i++) {
		auto obj = Game::CreateUIComponent(game2UIData[i]);
		if (obj) {
			uiComponents[i] = std::move(obj);
		}
	}

	for (int i = 0; i < PANEL_UI_COUNT; i++) {
		auto obj = Game::CreateUIComponent(panelUIData[i]);
		if (obj) {
			panelComponents[i] = std::move(obj);
		}
	}
}

void Game2UI::Update() {

}

std::unique_ptr<UIComponent>* Game2UI::GetUIComponents() {
	return uiComponents.data();
}

size_t Game2UI::GetUIComponentCount() const {
	return uiComponents.size();
}

std::unique_ptr<UIComponent>* Game2UI::GetPanelComponents() {
	if (panelComponents.empty()) return nullptr;
	return panelComponents.data();
}

size_t Game2UI::GetPanelComponentCount() const {
	return panelComponents.size();
}