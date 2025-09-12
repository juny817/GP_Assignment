#include "MainMenu.h"
#include "Game.h"
#include "Input.h"
#include "GameObject.h"
#include "SquareSprite.h"
#include "Cursor.h"
#include "UIComponent.h"
#include "UI.h"
#include "Texture.h"
#include "SoundManager.h"

void MainMenu::Init() {
    backGround = std::make_unique<SquareSprite>(
        std::make_shared<Texture>("Assets/mainMenuBG.jpg", 2048, 1024),
        D3DXVECTOR2{ 0, 0 },
        D3DXVECTOR2{ 0.65, 0.75 },
        D3DXVECTOR2{ 0, 0 },
        RECT{ 0, 0, 2048, 1024 },
        D3DCOLOR_ARGB(255, 255, 255, 255),
        0, true, 0, 1, 1, 1, 1, 1, 1
    );
    backGround->Load();
	ui->Init();
}

void MainMenu::Update(int framesToUpdate) {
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


std::unique_ptr<GameObject>* MainMenu::GetGameObjects() {
    if (gameObjects.empty()) {
        return nullptr;
    }
    return gameObjects.data();
}

size_t MainMenu::GetGameObjectsCount() const {
    return SIZE;
}

UI* MainMenu::GetUI() {
    return ui.get();
}