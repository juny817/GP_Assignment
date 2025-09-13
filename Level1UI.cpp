#include "Level1UI.h"
#include "Label.h"
#include "Text.h"
#include "Graphics.h"
#include "Game.h"
#include <iostream>

void Level1UI::Init() {

	for (int i = 0; i < LEVEL1_UI_COUNT; i++) {
		auto obj = Game::CreateUIComponent(level1UIData[i]);
		if (obj) {
			uiComponents[i] = std::move(obj);
		}
	}

	for (int i = 0; i < PANELLV1_UI_COUNT; i++) {
		auto obj = Game::CreateUIComponent(panelLv1UIData[i]);
		if (obj) {
			panelComponents[i] = std::move(obj);
		}
	}
}

void Level1UI::Update() {

}

std::unique_ptr<UIComponent>* Level1UI::GetUIComponents() {
	return uiComponents.data();
}

size_t Level1UI::GetUIComponentCount() const {
	return uiComponents.size();
}

std::unique_ptr<UIComponent>* Level1UI::GetPanelComponents() {
	if (panelComponents.empty()) return nullptr;
	return panelComponents.data();
}

size_t Level1UI::GetPanelComponentCount() const {
	return panelComponents.size();
}