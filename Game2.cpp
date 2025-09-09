#include "Game2.h"
#include "Game.h"
#include "Input.h"
#include "UI.h"
#include "GameObject.h"
#include "Sprite.h"
#include "SquareSprite.h"
#include <iostream>
#include "InteractableObject.h"

void Game2::Init() {

    for (int i = 0; i < GAME2_OBJ_COUNT; i++) {
        auto obj = Game::CreateGameObject(game2GameObjectData[i]);
        if (obj) {
            gameObjects[i] = std::move(obj);
        }
    }
}

void Game2::Update(int framesToUpdate) {

    for (int i = 0; i < framesToUpdate; i++)
    {
        Game::AddGlobalFrame();

        for (const auto& obj : gameObjects) {
            if (obj && obj->GetStatus()) {
                obj->Update();
            }
        }

        if (auto squareSprite = AsSquareSprite(gameObjects[1]->GetSprite())) {
            for (auto& obj : gameObjects) {
                if (!obj || !obj->GetStatus() ) continue;

                auto otherSquare = AsSquareSprite(obj->GetSprite());
                /*if (auto obj = AsInteractableObject(gameObjects[1].get()))
                {
                    if (obj->GetAnimationState() == Game::AnimationState::Move)
                    {
                        continue;
                    }
                }*/
                
                if (!otherSquare || otherSquare == squareSprite) continue;

                if (squareSprite->CollisionDetector(*otherSquare)) {
                    if (auto iObj = AsInteractableObject(gameObjects[1].get())) {
                        iObj->Stop();
                    }
                }
            }
        }

        

       /* if (Input::KEYDOWN(Input::diKeys, DIK_I))
        {
            gameObjects[0]->SetStatus(false);
        }

        if (Input::KEYDOWN(Input::diKeys, DIK_O))
        {
            gameObjects[0]->SetStatus(true);
        }*/

        if (Input::KEYDOWN(Input::diKeys, DIK_Q))
        {
            Game::RequestChangeState(Game::GameState::MainMenu);
        }
    }
}

std::unique_ptr<GameObject>* Game2::GetGameObjects() {
    return gameObjects.data();
}

size_t Game2::GetGameObjectsCount() const {
    return GAME2_OBJ_COUNT;
}

UI* Game2::GetUI() {
    return nullptr;
}