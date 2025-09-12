#include "GameOverUI.h"
#include "Label.h"
#include "Text.h"
#include "Graphics.h"
#include "Game.h"

void GameOverUI::Init() {

	for (int i = 0; i < GAMEOVER_UI_COUNT; i++) {
		auto obj = Game::CreateUIComponent(gameOverUIData[i]);
		if (obj) {
			uiComponents[i] = std::move(obj);
		}
	}
}

void GameOverUI::Update() {

}

std::unique_ptr<UIComponent>* GameOverUI::GetUIComponents() {
	return uiComponents.data();
}

size_t GameOverUI::GetUIComponentCount() const {
	return uiComponents.size();
}

std::unique_ptr<UIComponent>* GameOverUI::GetPanelComponents() {
	return nullptr;
}

size_t GameOverUI::GetPanelComponentCount() const {
	return 0;
}