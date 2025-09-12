#include "GameOver.h"
#include "Game.h"
#include "Input.h"
#include "GameObject.h"
#include "SquareSprite.h"
#include "Cursor.h"
#include "UIComponent.h"
#include "UI.h"
#include "Texture.h"
#include "SoundManager.h"

void GameOver::Init() {
    ui->Init();
}

void GameOver::Update(int framesToUpdate) {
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


std::unique_ptr<GameObject>* GameOver::GetGameObjects() {
    return gameObjects.data();
}

size_t GameOver::GetGameObjectsCount() const {
    return SIZE;
}

UI* GameOver::GetUI() {
    return ui.get();
}