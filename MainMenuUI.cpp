#include "MainMenuUI.h"
#include "Label.h"
#include "Text.h"
#include "Graphics.h"
#include "Game.h"

void MainMenuUI::Init() {
	
	for (int i = 0; i < MAINMENU_UI_COUNT; i++) {
		auto obj = Game::CreateUIComponent(mainMenuUIData[i]);
		if (obj) {
			uiComponents[i] = std::move(obj);
		}
	}
}

void MainMenuUI::Update() {
	
}

std::unique_ptr<UIComponent>* MainMenuUI::GetUIComponents() {
	return uiComponents.data();
}

size_t MainMenuUI::GetUIComponentCount() const {
	return uiComponents.size();
}

std::unique_ptr<UIComponent>* MainMenuUI::GetPanelComponents() {
	return nullptr;
}

size_t MainMenuUI::GetPanelComponentCount() const {
	return 0;
}