#include "Level1.h"
#include "Game.h"
#include "Input.h"
#include "UI.h"
#include "GameObject.h"
#include "CircleSprite.h"
#include "SquareSprite.h"
#include "GameWnd.h"
#include "Cursor.h"
#include <iostream>
#include "Sprite.h"
#include "Button.h"
#include "Texture.h"
#include "SoundManager.h"
#include "cmath"

void Level1::Init() {
    
    for (int i = 0; i < LEVEL1_OBJ_COUNT; i++) {
        auto obj = Game::CreateGameObject(level1GameObjectData[i]);
        if (obj) {
            gameObjects[i] = std::move(obj);
        }
    }

    ui->Init();

    for (int i = 1; i <= 5; i++) {
        auto meteor = AsMeteor(gameObjects[i].get()); 
        meteor->SetMass(40);
        int randomInRange = 1 + (rand() % (20 - 1 + 1));
        meteor->SetRotationSpeed(randomInRange);
        meteor->SetVelocity({0,(float)randomInRange});  
        if (meteor->GetStatus() == false) {
            meteor->RespawnMeteor();
        }
    }

    auto components = ui->GetPanelComponents();
    if (components)
    {
        if (auto btn = dynamic_cast<Button*>(components[1].get()))
        {
            btn->SetAction([this]() {
                Resume();
                });
        }
    }

    rockTexture = std::make_shared<Texture>(
        "Assets/The_Rock.png", 128, 1024
    );

    rockTexture->Load();

    panel = std::make_unique<SquareSprite>(
        std::make_shared<Texture>("Assets/whiteBg.png", 512, 512),
        D3DXVECTOR2{ 0, 0 },
        D3DXVECTOR2{ 5, 3 },
        D3DXVECTOR2{ 256, 256 },
        RECT{ 0, 0, 512, 512 },
        D3DCOLOR_ARGB(220, 0, 0, 0),
        0, false, 0, 1, 1, 1, 1, 1, 1
    );

    panel->Load();
}

void Level1::Update(int framesToUpdate) {

    for (int i = 0; i < framesToUpdate; i++)
    {
        Game::AddGlobalFrame();
        if (!pause)
        {
            for (const auto& obj : gameObjects) {
                if (obj && obj->GetStatus()) {
                    obj->Update();
                }

                for (int i = 1; i <= 5; i++) {
                    if (auto meteor = AsMeteor(gameObjects[i].get())) {
                        auto meteorSprite = AsCircleSprite(meteor->GetSprite());
                        float meteorWidth = meteorSprite->GetSpriteWidth();
                        float meteorHeight = meteorSprite->GetSpriteHeight();
                        D3DXVECTOR2 center = { meteorWidth / 2.0f, meteorHeight / 2.0f };
                        meteorSprite->SetCenter(center);

                        if (meteor->GetStatus() == false) {
                            meteor->RespawnMeteor();
                        }

                        if (auto playerObj = AsPlayer(gameObjects[0].get())) {
                            auto playerSprite = AsCircleSprite(playerObj->GetSprite());
                            if (playerSprite->CollisionDetector(*meteorSprite)) {
                                D3DXVECTOR2 playerPos = playerSprite->GetPosition();
                                D3DXVECTOR2 meteorPos = meteorSprite->GetPosition();
                                D3DXVECTOR2 playerVel = playerObj->GetVelocity();
                                D3DXVECTOR2 meteorVel = meteor->GetVelocity();
                                D3DXVECTOR2 normalMtToPlayer = meteorPos - playerPos;
                                float distanceMtToPly = sqrt(normalMtToPlayer.x * normalMtToPlayer.x + normalMtToPlayer.y * normalMtToPlayer.y);

                                if (distanceMtToPly > 0.0f) {
                                    normalMtToPlayer.x /= distanceMtToPly;
                                    normalMtToPlayer.y /= distanceMtToPly;
                                }
                                else {
                                    normalMtToPlayer = D3DXVECTOR2(1.0f, 0.0f);
                                }

                                float overlap = (playerSprite->GetRadius() + meteorSprite->GetRadius()) - distanceMtToPly;
                                if (overlap > 0) {
                                    D3DXVECTOR2 separation = normalMtToPlayer * (overlap * 0.5f);
                                    playerPos -= separation;
                                    meteorPos += separation;
                                    playerSprite->SetPosition(playerPos);
                                    meteorSprite->SetPosition(meteorPos);
                                }
                                
                                D3DXVECTOR2 relativeVelMtToPly = meteorVel - playerVel;
                                float velAlongNorMtToPly = D3DXVec2Dot(&relativeVelMtToPly, &normalMtToPlayer);

                                if (velAlongNorMtToPly > 0) {
                                    continue;
                                }

                                float restitution = 0.5f;
                                float impulseScalar = -(1 + restitution) * velAlongNorMtToPly / (1 / playerObj->GetMass() + 1 / meteor->GetMass());
                                D3DXVECTOR2 impulse = impulseScalar * normalMtToPlayer;

                                playerVel -= impulse / playerObj->GetMass();
                                meteorVel += impulse / meteor->GetMass();

                                playerObj->SetVelocity(playerVel);
                                meteor->SetVelocity(meteorVel);
                                
                                if (playerPos.y - playerSprite->GetFrameHeight() > GameWnd::GetHeight() + playerSprite->GetFrameHeight()) {
                                    Game::RequestChangeState(Game::GameState::GameOverLevel1);
                                }

                                hp--;

                                if (hp <= 0) {
                                    Game::RequestChangeState(Game::GameState::GameOverLevel1);
                                }
                            }



                            auto component = ui->GetUIComponents();
                            std::string content = "";

                            content = "HP: " + std::to_string(hp);
                            component[0]->getText()->SetContent(content.c_str());
                        }
                    }
                }
            }

            if (auto playerObj = AsPlayer(gameObjects[0].get())){
                auto component = ui->GetUIComponents();
                std::string content = "";

                content = "HP: " + std::to_string(hp);
                component[0]->getText()->SetContent(content.c_str());

                if (countdownTime >= 0.0f) {
                    countdownTime += deltaTime;
                    int seconds = static_cast<int>(countdownTime);
                    content = "Time: " + std::to_string(seconds);
                    component[1]->getText()->SetContent(content.c_str());

                    for (int i = 1; i <= 5; i++) {
                        if (auto meteor = AsMeteor(gameObjects[i].get())) {
                            if (meteor->GetStatus() == false) {
                                meteor->RespawnMeteor();
                            }
                        }
                    }
                }
             /*if (Input::KEYDOWN(Input::diKeys, DIK_K))
                    Game::RequestChangeState(Game::GameState::GameOverLevel1);*/
            }

            if (Input::KEYDOWN(Input::diKeys, DIK_P))
            {
                Pause();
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
    if (pause)
    {
        auto components = ui->GetPanelComponents();
        if (components)
        {
            Game::GetCursor()->Logic(components, ui->GetPanelComponentCount());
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
    return ui.get();
}

void Level1::Resume() {
    pause = false;
    panel->SetVisible(false);
    auto components = ui->GetPanelComponents();
    if (components)
    {
        for (size_t i = 0; i < ui->GetPanelComponentCount(); i++)
        {
            components[i]->setActive(false);
        }
    }
}

void Level1::Pause() {
    pause = true;
    panel->SetVisible(true);
    auto components = ui->GetPanelComponents();
    if (components)
    {
        for (size_t i = 0; i < ui->GetPanelComponentCount(); i++)
        {
            components[i]->setActive(true);
        }
    }
}
