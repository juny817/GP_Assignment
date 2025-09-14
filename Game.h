#pragma once
#include <d3dx9.h>
#include <memory>
#include <functional>
#include <unordered_map>
#include <stack>

class Cursor;
class SquareSprite;
struct GameObjectData;
struct UIComponentData;
class GameObject;
class UIComponent;
class Scene;
class Timer;
class SoundManager;
namespace Game {
    enum class GameState {
        MainMenu,
        Level1,
        Game2,
        GameOver,
        GameOverLevel1
    };

    enum class FrameDirection {
        Horizontal,
        Vertical
    };

    enum class AnimationState {
        Idle,
        Move
    };

    // --- Game Loop ---
    bool InitGame();
    void Update();
    void Render();

    // --- Scene Management ---
    void RequestChangeState(GameState newState);
    void ProcessStateChange();

    // --- Functions ---
    RECT CalcFrameRect(int currentFrame, int ttlCol, int ttlRow,
        int textureWidth, int textureHeight,
        FrameDirection dir);

    D3DXVECTOR2 CalcRectCenter(const RECT& renderRect);

    std::unique_ptr<GameObject> CreateGameObject(const GameObjectData& data);

    std::unique_ptr<UIComponent> CreateUIComponent(const UIComponentData& data);

    // --- Getter ---
    GameState GetGameState();
    int GetFPS();
    int GetGlobalFrame();
    D3DXVECTOR2 GetGravity();
    SoundManager& GetSound();
    Cursor* GetCursor();
    float GetDeltaTime();
    bool GetTutorial();

    // --- Setter ---
    void SetFPS(int fps);
    void AddGlobalFrame();
    void SetGravity(D3DXVECTOR2 g);
    void SetCursor(std::unique_ptr<Cursor> newCursor);
    void SetTutorial(bool t);
}
