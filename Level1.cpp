#include "Level1.h"
#include "Game.h"
#include "Input.h"
#include "UI.h"
#include <iostream>
#include "Sprite.h"

void Level1::Init() {

    for (int i = 0; i < LEVEL1_OBJ_COUNT; i++) {
        auto obj = Game::CreateGameObject(level1GameObjectData[i]);
        if (obj) {
            gameObjects[i] = std::move(obj);
        }
    }

}

void Level1::Update(int framesToUpdate) {

	for (int i = 0; i < framesToUpdate; i++) 
	{
        Game::AddGlobalFrame();

        for (const auto& obj : gameObjects ) {
            if (obj && obj->GetStatus()) {
                obj->Update();
            }
        }

        if (Input::KEYDOWN(Input::diKeys, DIK_I))
        {
            gameObjects[0]->SetStatus(false);
        }

        if (Input::KEYDOWN(Input::diKeys, DIK_O))
        {
            gameObjects[0]->SetStatus(true);
        }

        if (Input::KEYDOWN(Input::diKeys, DIK_Q))
        {
            Game::RequestChangeState(Game::GameState::MainMenu);
        }
	}
}

std::unique_ptr<GameObject>* Level1::GetGameObjects() {
    return gameObjects.data();
}

size_t Level1::GetGameObjectsCount() const {
    return LEVEL1_OBJ_COUNT;
}

UI* Level1::GetUI() {
    return nullptr;
}