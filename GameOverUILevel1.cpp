#include "GameOverUILevel1.h"
#include "Label.h"
#include "Text.h"
#include "Graphics.h"
#include "Game.h"

void GameOverUILevel1::Init() {

	for (int i = 0; i < GAMEOVERLEVEL1_UI_COUNT; i++) {
		auto obj = Game::CreateUIComponent(gameOverLevel1UIData[i]);
		if (obj) {
			uiComponents[i] = std::move(obj);
		}
	}
}

void GameOverUILevel1::Update() {

}

std::unique_ptr<UIComponent>* GameOverUILevel1::GetUIComponents() {
	return uiComponents.data();
}

size_t GameOverUILevel1::GetUIComponentCount() const {
	return uiComponents.size();
}

std::unique_ptr<UIComponent>* GameOverUILevel1::GetPanelComponents() {
	return nullptr;
}

size_t GameOverUILevel1::GetPanelComponentCount() const {
	return 0;
}