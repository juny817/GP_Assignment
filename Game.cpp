#include "Game.h"
#include "Timer.h"

#include "Scene.h"
#include "MainMenu.h"
#include "Level1.h"
#include "Game2.h"
#include "GameOver.h"
#include "GameOverLevel1.h"

#include "SoundManager.h"

#include "GameObject.h"
#include "Player.h"
#include "Environment.h"
#include "InteractableObject.h"
#include "Enermy.h"

#include "DataTypes.h"

#include "Sprite.h"
#include "CircleSprite.h"
#include "SquareSprite.h"
#include "Texture.h"

#include "UIComponent.h"
#include "Label.h"
#include "Button.h"

#include "Input.h"
#include "Cursor.h"
#include "ArrowCursor.h"
#include "GameWnd.h"


namespace {
    // private
    Timer frameTimer;
    int FPS = 60;
    int globalFrame = 0;
    D3DXVECTOR2 gravity = { 0, 0 };
    bool tutorial = true;

    Game::GameState gameState = Game::GameState::MainMenu;
    Game::GameState pendingState = Game::GameState::MainMenu;
    bool hasPendingChange = false;

    std::unique_ptr<Cursor> cursor;
    SoundManager sound;
    
    std::unordered_map<Game::GameState, std::function<std::unique_ptr<Scene>()>> sceneRegistry;
    std::stack<std::unique_ptr<Scene>> sceneStack;

    void RegisterScene(Game::GameState state, std::function<std::unique_ptr<Scene>()> creator) {
        sceneRegistry[state] = std::move(creator);
    }

    void PushScene(std::unique_ptr<Scene> scene) {
        scene->Init();
        sceneStack.push(std::move(scene));
    }

    void PopScene() {
        if (sceneStack.size() > 1) {
            // remain MainMenu scene
            sceneStack.pop();
        }
    }

    std::shared_ptr<Sprite> CreateSprite(const GameObjectData& data) {
        auto texture = std::make_shared<Texture>(data.texturePath, data.textureWidth, data.textureHeight);

        Game::FrameDirection dir = (data.renderType == GameObjectData::RenderType::Horizontal)
            ? Game::FrameDirection::Horizontal : Game::FrameDirection::Vertical;

        RECT rect = data.calcRenderRect ? Game::CalcFrameRect(data.currentFrame, data.ttlCol, data.ttlRow,
            data.textureWidth, data.textureHeight, dir) : data.renderRect;
        
        D3DXVECTOR2 center = (data.calcCenter) ? Game::CalcRectCenter(rect) : data.center;

        if (data.spriteType == GameObjectData::SpriteType::Circle) {
            return std::make_shared<CircleSprite>(
                texture, data.position, data.scale, center, rect,
                data.color, data.rotation, data.isVisible,
                data.currentFrame, data.ttlFrames, data.ttlRow, data.ttlCol,
                data.zOrder, data.framesPerStep, data.usedFrames
            );
        }
        else {
            return std::make_shared<SquareSprite>(
                texture, data.position, data.scale, center, rect,
                data.color, data.rotation, data.isVisible,
                data.currentFrame, data.ttlFrames, data.ttlRow, data.ttlCol,
                data.zOrder, data.framesPerStep, data.usedFrames
            );
            
        }
    }

    std::unique_ptr<SquareSprite> CreateButtonSprite(const UIComponentData& data) {
        auto texture = std::make_shared<Texture>(data.spriteTexturePath, data.textureWidth, data.textureHeight);

        D3DXVECTOR2 center = (data.calcCenter) ? Game::CalcRectCenter(data.spriteRect) : data.center;
        
        return std::make_unique<SquareSprite>(
                texture, data.position, data.scale, center, data.spriteRect,
                D3DCOLOR_XRGB(255, 255, 255), data.rotation, data.isVisible,
                0, 1, 1, 1,
                data.zOrder, 1, 1
            );
    }

    void SetButtonAction(Button* button, UIComponentData::ButtonEvent buttonEvent)
    {
        if (button)
        {
            switch (buttonEvent)
            {
            case UIComponentData::ButtonEvent::MainMenu:
                button->SetAction([]() {
                    RequestChangeState(Game::GameState::MainMenu);
                    });
                break;
            case UIComponentData::ButtonEvent::Level1:
                button->SetAction([]() {
                    RequestChangeState(Game::GameState::Level1);
                    });
                break;
            case UIComponentData::ButtonEvent::Game2:
                button->SetAction([]() {
                    RequestChangeState(Game::GameState::Game2);
                    });
                break;
            case UIComponentData::ButtonEvent::Quit:
                button->SetAction([]() {
                    PostMessage(GameWnd::GetHWnd(), WM_CLOSE, 0, 0);
                    });
                break;
            default:
                break;
            }
        }
    }
}

namespace Game {

    bool InitGame() {
        RegisterScene(GameState::MainMenu, []() { return std::make_unique<MainMenu>(); });
        RegisterScene(GameState::Level1, []() { return std::make_unique<Level1>(); });
        RegisterScene(GameState::Game2, []() { return std::make_unique<Game2>(); });
        RegisterScene(GameState::GameOver, []() { return std::make_unique<GameOver>(); });
        RegisterScene(GameState::GameOverLevel1, []() { return std::make_unique<GameOverLevel1>(); });

        sceneStack.push(std::make_unique<MainMenu>());
        sceneStack.top()->Init();

        frameTimer.Init(FPS);

        cursor = std::make_unique<ArrowCursor>(
            std::make_shared<SquareSprite>(
                std::make_shared<Texture>("Assets/pointer.png", 32, 32),
                D3DXVECTOR2{ 300.0f, 300.0f },
                D3DXVECTOR2{ 1.0f, 1.0f },
                D3DXVECTOR2{ 12.0f, 12.0f },
                CalcFrameRect(0, 1, 1, 32, 32, FrameDirection::Horizontal),
                D3DCOLOR_ARGB(255, 255, 255, 255),
                0,
                true,
                0,
                1,
                1,
                1,
                1,
                1,
                1
            ),
            true
        );

        if (cursor)
        {
            cursor->Load();
        }
        sound.InitializeAudio();
        sound.LoadSounds();
        sound.PlayBGM();
        return true;
    }

    void Update() {
        if (!sceneStack.empty()) {
            sceneStack.top()->Update(frameTimer.FramesToUpdate());
        }
    }

    void Render() {
        if (!sceneStack.empty()) {
            sceneStack.top()->Render();
        }
    }

    void RequestChangeState(GameState newState) {
        pendingState = newState;
        hasPendingChange = true;
    }

    void ProcessStateChange() {
        if (!hasPendingChange) return;

        if (pendingState == GameState::MainMenu) {
            while (sceneStack.size() > 1) {
                sound.PlayBGM();
                sceneStack.pop();
            }
        }
        else {
            PopScene();
            auto it = sceneRegistry.find(pendingState);
            if (it != sceneRegistry.end()) {
                switch (pendingState)
                {
                case Game::GameState::MainMenu:
                    GameWnd::ModifyWindowText("Main Menu");
                    sound.PlayBGM();
                    break;
                case Game::GameState::Level1:
                    GameWnd::ModifyWindowText("Space Cleaner");
                    sound.PlayCombatBGM();
                    break;
                case Game::GameState::Game2:
                    GameWnd::ModifyWindowText("Slime Out!");
                    sound.PlayCombatBGM();
                    break;
                case Game::GameState::GameOver:
                    GameWnd::GameOverWindowText();
                    sound.PlayGameOverBGM();
                    break;
                default:
                    break;
                }
                PushScene(it->second());
            }
        }

        gameState = pendingState;
        hasPendingChange = false;
    }

    RECT CalcFrameRect(int currentFrame, int ttlCol, int ttlRow,
        int textureWidth, int textureHeight,
        FrameDirection dir) {
        int spriteWidth = textureWidth / ttlCol;
        int spriteHeight = textureHeight / ttlRow;

        int col = 0, row = 0;
        switch (dir) {
        case FrameDirection::Horizontal:
            col = currentFrame % ttlCol;
            row = currentFrame / ttlCol;
            break;
        case FrameDirection::Vertical:
            col = currentFrame / ttlRow;
            row = currentFrame % ttlRow;
            break;
        }

        RECT rect;
        rect.left = col * spriteWidth;
        rect.top = row * spriteHeight;
        rect.right = rect.left + spriteWidth;
        rect.bottom = rect.top + spriteHeight;
        return rect;
    }

    D3DXVECTOR2 CalcRectCenter(const RECT& renderRect) {
        float spriteWidth = renderRect.right - renderRect.left;
        float spriteHeight = renderRect.bottom - renderRect.top;
        return { spriteWidth / 2.0f, spriteHeight / 2.0f };
    }

    std::unique_ptr<GameObject> CreateGameObject(const GameObjectData& data) {
        auto sprite = CreateSprite(data);
        if (!sprite) return nullptr;
        sprite->SetFrameDir((data.renderType == GameObjectData::RenderType::Horizontal) ? FrameDirection::Horizontal : FrameDirection::Vertical);
        
        if (data.calcCollisionRect)
        {
            sprite->SetFrameWidth(data.renderRect.right - data.renderRect.left);
            sprite->SetFrameHeight(data.renderRect.bottom - data.renderRect.top);
        }
        else
        {
            sprite->SetFrameWidth(data.collisionRect.right - data.collisionRect.left);
            sprite->SetFrameHeight(data.collisionRect.bottom - data.collisionRect.top);
        }
        
        std::unique_ptr<GameObject> obj = nullptr;

        switch (data.type)
        {
        case GameObjectData::Type::Player:
            obj = std::make_unique<Player>(sprite, data.active);
            break;
        case GameObjectData::Type::Environment:
            obj = std::make_unique<Environment>(sprite, data.active);
            break;
        case GameObjectData::Type::Interactable:
            obj = std::make_unique<InteractableObject>(sprite, data.active);
            break;
        case GameObjectData::Type::Enermy:
            obj = std::make_unique<Enermy>(sprite, data.active);
            break;
        case GameObjectData::Type::Meteor:
            obj = std::make_unique<Meteor>(sprite, data.active);
            break;
        default:
            obj = std::make_unique<Environment>(sprite, data.active);
        }

        if (obj) obj->Load();
        return obj;
    }

    std::unique_ptr<UIComponent> CreateUIComponent(const UIComponentData& data) {
        std::unique_ptr<Text> text = std::make_unique<Text>(
            data.textRect,
            data.content,
            data.format,
            data.color,
            data.chLength,
            data.fontType
        );
        std::unique_ptr<UIComponent> obj = nullptr;

        if (data.fontType == Graphics::FontType::Button)
        {
            auto sprite = CreateButtonSprite(data);
            if (!sprite) return nullptr;
            sprite->Load();
            if (data.calcCollisionRect)
            {
                sprite->SetFrameWidth(data.spriteRect.right - data.spriteRect.left);
                sprite->SetFrameHeight(data.spriteRect.bottom - data.spriteRect.top);
            }
            else
            {
                sprite->SetFrameWidth(data.collisionRect.right - data.collisionRect.left);
                sprite->SetFrameHeight(data.collisionRect.bottom - data.collisionRect.top);
            }
            std::unique_ptr<Button> buttonObj = std::make_unique<Button>(std::move(sprite), std::move(text), data.active);
            SetButtonAction(buttonObj.get(), data.buttonEvent);
            obj = std::move(buttonObj);
            
        }
        else
        {
            obj = std::make_unique<Label>(std::move(text), data.active);
        }

        return obj;
    }

    // --- Getter ---
    GameState GetGameState() { return gameState; }
    int GetFPS() { return FPS; }
    int GetGlobalFrame() { return globalFrame; }
    D3DXVECTOR2 GetGravity() { return gravity; }
    SoundManager& GetSound() { return sound; }
    Cursor* GetCursor() {
        return cursor.get();
    }
    float GetDeltaTime() { return frameTimer.GetDeltaTime(); };
    bool GetTutorial() { return tutorial; }

    // --- Setter ---
    void SetFPS(int fps) {
        FPS = fps;
        frameTimer.SetFPS(FPS);
    }
    void AddGlobalFrame() { globalFrame++; }
    void SetGravity(D3DXVECTOR2 g) { gravity = g; }
    void SetCursor(std::unique_ptr<Cursor> newCursor) {
        cursor = std::move(newCursor);
    }
    void SetTutorial(bool t) { tutorial = t; }

}
