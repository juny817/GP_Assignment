#include "GameOverLevel1.h"
#include "Game.h"
#include "Input.h"
#include "GameObject.h"
#include "SquareSprite.h"
#include "Cursor.h"
#include "UIComponent.h"
#include "UI.h"
#include "Texture.h"
#include "SoundManager.h"

void GameOverLevel1::Init() {
    ui->Init();
}

void GameOverLevel1::Update(int framesToUpdate) {
    for (int i = 0; i < framesToUpdate; i++) {
        Game::AddGlobalFrame();

        auto components = ui->GetUIComponents();
        if (components)
        {
            Game::GetCursor()->Logic(components, ui->GetUIComponentCount());
        }
        Game::GetSound().UpdateSounds();
    }
}

std::unique_ptr<GameObject>* GameOverLevel1::GetGameObjects() {
    return gameObjects.data();
}

size_t GameOverLevel1::GetGameObjectsCount() const {
    return SIZE;
}

UI* GameOverLevel1::GetUI() {
    return ui.get();
}