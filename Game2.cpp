#include "Game2.h"
#include "Game.h"
#include "Input.h"
#include "UI.h"
#include "GameObject.h"
#include "Sprite.h"
#include "SquareSprite.h"
#include <iostream>
#include "InteractableObject.h"
#include <cstdlib>
#include "GameWnd.h"
#include "Cursor.h"
#include "Button.h"
#include "Texture.h"
#include "SoundManager.h"

void Game2::Init() {

    randomNum = std::rand() % 2;

    Enermy::MoveDir dir = static_cast<Enermy::MoveDir>(randomNum);

    for (int i = 0; i < GAME2_OBJ_COUNT; i++) {
        auto obj = Game::CreateGameObject(game2GameObjectData[i]);
        if (obj) {
            gameObjects[i] = std::move(obj);
        }
    }

    AsInteractableObject(gameObjects[5].get())->setMovable(true);
    AsInteractableObject(gameObjects[3].get())->SetAnimationState(Game::AnimationState::Move);

    ui->Init();

    if (auto enermy = AsEnermy(gameObjects[4].get()))
    {
        int difficultyValue;
        if (Game::GetTutorial())
        {
            difficulty = Difficulty::Tutorial;
            difficultyValue = static_cast<int>(difficulty);
            enermy->SetPower(difficultyValue);
            completeTutorial = false;
        }
        else {
            difficulty = Difficulty::Easy;
            difficultyValue = static_cast<int>(difficulty);
            enermy->SetPower(difficultyValue);
            completeTutorial = true;
            enermy->SetMoveDir(dir);
        }
    }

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

    blueSlimeTexture = std::make_shared<Texture>(
        "Assets/blueSlime.png", 896, 44
    );
    blueSlimeTexture->Load();

    greenSlimeTexture = std::make_shared<Texture>(
        "Assets/greenSlime.png", 896, 44
    );
    greenSlimeTexture->Load();

    redSlimeTexture = std::make_shared<Texture>(
        "Assets/redSlime.png", 896, 44
    );
    redSlimeTexture->Load();
    
}

void Game2::Update(int framesToUpdate) {

    for (int i = 0; i < framesToUpdate; i++)
    {
        Game::AddGlobalFrame();

        if (!pause)
        {
            for (const auto& obj : gameObjects) {
                if (obj && obj->GetStatus()) {
                    obj->Update();
                }
            }

            if (auto boxObj = AsInteractableObject(gameObjects[5].get()))
            {
                auto component = ui->GetUIComponents();
                std::string content = "";
                auto enermy = AsEnermy(gameObjects[4].get());

                if (difficulty != Difficulty::Tutorial) {
                    content = "";
                    component[7]->getText()->SetContent(content.c_str());
                }

                if (auto boxSprite = AsSquareSprite(boxObj->GetSprite())) {
                
                    if (boxSprite->GetPosition().x == 140 && boxSprite->GetPosition().y == 400 && boxHit)
                    {
                        boxHit = false;
                        if (enermyHit && difficulty != Difficulty::Tutorial)
                        {
                            enermyHit = false;
                            RandomEnermyPos(enermy);
                        }
                    }

                    if (auto arrowObj = AsInteractableObject(gameObjects[3].get()))
                    {
                        if (auto slimeSprite = AsSquareSprite(gameObjects[4]->GetSprite()))
                        {
                            if (boxSprite->CollisionDetector(*slimeSprite) && !boxHit) {
                                Game::GetSound().PlayBoxBreakSound(boxSprite->GetPosition(), gameObjects[3].get()->GetSprite()->GetPosition());
                                Game::GetSound().PlaySlimeHitSound(slimeSprite->GetPosition(), gameObjects[3].get()->GetSprite()->GetPosition());
                                boxHit = true;
                                if (difficulty == Difficulty::Tutorial)
                                {
                                    Game::SetTutorial(false);
                                    changeDifficulty = true;
                                    if (!stageWin) {
                                        Game::GetSound().StopBGM();
                                        Game::GetSound().PlayStageWinSound();
                                    }
                                    stageWin = true;
                                    content = "Congratulations! You’ve completed the tutorial!\nPress Y to start the next challenge!";
                                    component[7]->getText()->SetContent(content.c_str());
                                }
                                else
                                {
                                    enermyHit = true;
                                    if (boxLeft > 0) boxLeft--;
                                    if (enermyLeft > 0) enermyLeft--;
                                }
                                boxObj->PlayAnimation();
                                arrowObj->ResetRotation();
                                enermy->SetStatus(false);
                                
                            }
                        }
                        if (auto groundSprite = AsSquareSprite(gameObjects[0]->GetSprite()))
                        {
                            if (boxSprite->CollisionDetector(*groundSprite) && !boxHit) {
                                Game::GetSound().PlayBoxBreakSound(boxSprite->GetPosition(), gameObjects[3].get()->GetSprite()->GetPosition());
                                boxHit = true;
                                boxObj->PlayAnimation();
                                arrowObj->ResetRotation();
                                if (difficulty != Difficulty::Tutorial) {
                                    if (boxLeft > 0) boxLeft--;
                                }
                                
                            }
                        }
                    }
                }

                int angle = boxObj->getAngle() % 360;
                int displayAngle = 0;

                if (angle <= 90) {
                    displayAngle = angle;
                }
                else if (angle >= 270) {
                    displayAngle = angle - 360;
                }
                content = "[W]/[S] to adjust angle\nAngle: "
                    + std::to_string(displayAngle)
                    + "°";
                component[0]->getText()->SetContent(content.c_str());
            
                int power = boxObj->getPower();
                content = "[A]/[D] to adjust power\nPower: " + std::to_string(power);
                component[1]->getText()->SetContent(content.c_str());

                int mass = boxObj->getMass();
                content = "[UP] increase mass\n[DOWN] decrease mass\nMass: " + std::to_string(mass);
                component[2]->getText()->SetContent(content.c_str());

                if (difficulty == Difficulty::Tutorial)
                {
                    content = "Box Left: ";
                    component[4]->getText()->SetContent(content.c_str());
                    content = "Enermy Left: ";
                    component[5]->getText()->SetContent(content.c_str());
                }
                else
                {
                    content = "Box Left: " + std::to_string(boxLeft);
                    component[4]->getText()->SetContent(content.c_str());
                    content = "Enermy Left: " + std::to_string(enermyLeft);
                    component[5]->getText()->SetContent(content.c_str());
                }

                content = "Difficulty: " + ToString(difficulty);
                component[6]->getText()->SetContent(content.c_str());
        
                if (enermyLeft <= 0)
                {
                    if (difficulty != Difficulty::Hard)
                    {
                        if (!stageWin) {
                            Game::GetSound().StopBGM();
                            Game::GetSound().PlayStageWinSound();
                        }
                        stageWin = true;
                        content = " You’ve completed the "+ ToString(difficulty)  +" Level!\nPress Y to start the next challenge!";
                    }
                    else {
                        if (!gameWin) {
                            Game::GetSound().StopBGM();
                            Game::GetSound().PlayGame2WinSound();
                        }
                        gameWin = true;
                        content = "No more slimy trouble... for now.\nPress Y to keep going!";
                    }
                    
                    component[7]->getText()->SetContent(content.c_str());
                    enermy->SetStatus(false);
                    if (Input::KEYDOWN(Input::diKeys, DIK_Y))
                    {
                        if (difficulty == Difficulty::Hard)
                        {
                            Game::RequestChangeState(Game::GameState::GameOver);
                        }
                        enermy->SetStatus(true);
                        difficulty++;

                        switch (difficulty)
                        {
                        case Game2::Difficulty::Easy:
                            EasyLevel();
                            break;
                        case Game2::Difficulty::Medium:
                            MediumLevel();
                            break;
                        case Game2::Difficulty::Hard:
                            HardLevel();
                            break;
                        default:
                            break;
                        }
                    }
                }

                if (boxLeft <= 0 && enermyLeft > 0)
                {
                    if (!gameLost) {
                        Game::GetSound().StopBGM();
                        Game::GetSound().PlayGame2LostSound();
                    }
                    gameLost = true;
                    content = "Slimed! You lost!\nPress Y to keep going!";
                    component[7]->getText()->SetContent(content.c_str());
                    enermy->SetStatus(false);
                    if (Input::KEYDOWN(Input::diKeys, DIK_Y)) {
                        Game::RequestChangeState(Game::GameState::GameOver);
                    }
                }
            } 
        }
        
        if (Input::KEYDOWN(Input::diKeys, DIK_Y) && changeDifficulty)
        {
            if (!completeTutorial)
            {
                EasyLevel();
            }
        }

        if (Input::KEYDOWN(Input::diKeys, DIK_P))
        {
            Pause();
        }

        if (pause)
        {
            auto components = ui->GetPanelComponents();
            if (components)
            {
                Game::GetCursor()->Logic(components, ui->GetPanelComponentCount());
            }
        }

        Game::GetSound().UpdateSounds();
    }
}

void Game2::Resume() {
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

void Game2::Pause() {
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

void Game2::RandomEnermyPos(Enermy* enermy) {
    if (!enermy) return;
    randomNum = std::rand() % 2;
    Enermy::MoveDir dir = static_cast<Enermy::MoveDir>(randomNum);
    float randPosX = 300.0f + static_cast<float>(std::rand()) / RAND_MAX * (GameWnd::GetWidth() - enermy->GetSprite()->GetSpriteWidth() - 300.0f);
    enermy->SetMoveDir(dir);
    enermy->GetSprite()->SetPosition({ randPosX , enermy->GetSprite()->GetPosition().y });
    enermy->SetStatus(true);
}

void Game2::EasyLevel() {
    if (auto enermy = AsEnermy(gameObjects[4].get()))
    {
        Game::GetSound().PlayCombatBGM();
        stageWin = false;
        float randPosX = 300.0f + static_cast<float>(std::rand()) / RAND_MAX * (GameWnd::GetWidth() - enermy->GetSprite()->GetSpriteWidth() - 300.0f);
        difficulty = Difficulty::Easy;
        enermy->SetPower(static_cast<int>(difficulty));
        completeTutorial = true;
        RandomEnermyPos(enermy);
    }
}

void Game2::MediumLevel() {
    if (auto enermy = AsEnermy(gameObjects[4].get()))
    {
        Game::GetSound().PlayCombatBGM();
        stageWin = false;
        boxLeft = 5;
        enermyLeft = 3;
        enermy->SetPower(static_cast<int>(difficulty));
        RandomEnermyPos(enermy);
        enermy->GetSprite()->SetTexture(greenSlimeTexture);
    }
}

void Game2::HardLevel() {
   
    if (auto enermy = AsEnermy(gameObjects[4].get()))
    {
        Game::GetSound().PlayCombatBGM();
        stageWin = false;
        boxLeft = 5;
        enermyLeft = 3;
        enermy->SetPower(static_cast<int>(difficulty));
        RandomEnermyPos(enermy);
        enermy->GetSprite()->SetTexture(redSlimeTexture);
    }
}

std::unique_ptr<GameObject>* Game2::GetGameObjects() {
    return gameObjects.data();
}

size_t Game2::GetGameObjectsCount() const {
    return GAME2_OBJ_COUNT;
}

UI* Game2::GetUI() {
    return ui.get();
}