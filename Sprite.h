#pragma once
#include <d3dx9.h>
#include <memory>
#include "Game.h"
#include "Texture.h"

//class Texture;
class Sprite {
public:
    Sprite(
        std::shared_ptr<Texture> texture,
        D3DXVECTOR2 position,
        D3DXVECTOR2 scale,
        D3DXVECTOR2 center,
        RECT renderRect,
        D3DCOLOR color,
        float rotation,
        bool isVisible,
        int currentFrame,
        int ttlFrames,
        int ttlRow,
        int ttlCol,
        int zOrder,
        int framesPerStep,
        int usedFrames
    );

    void Load();
    void Update();
    void Render();

    void UpdateAnimation(Game::AnimationState state);

    virtual ~Sprite() = default;
    // --- Getter / Setter ---
    std::shared_ptr<Texture> GetTexture() const;
    void SetTexture(const std::shared_ptr<Texture>& tex);

    const D3DXVECTOR2& GetPosition() const;
    void SetPosition(const D3DXVECTOR2& pos);

    const D3DXVECTOR2& GetScale() const;
    void SetScale(const D3DXVECTOR2& scl);

    const D3DXVECTOR2& GetCenter() const;
    void SetCenter(const D3DXVECTOR2& ctr);
    
    D3DXMATRIX& GetScaleMatrix();
    void SetScaleMatrix(const D3DXMATRIX& mat);

    RECT GetRenderRect() const;
    void SetRenderRect(const RECT& rect);

    D3DCOLOR GetColor() const;
    void SetColor(D3DCOLOR col);

    float GetRotation() const;
    void SetRotation(float rot);

    float GetSpriteWidth() const;
    void SetSpriteWidth(float w);

    float GetSpriteHeight() const;
    void SetSpriteHeight(float h);

    float GetFrameWidth() const;
    void SetFrameWidth(float w);

    float GetFrameHeight() const;
    void SetFrameHeight(float h);

    bool IsVisible() const;
    void SetVisible(bool visible);

    int GetTotalRow() const;
    void SetTotalRow(int row);

    int GetTotalCol() const;
    void SetTotalCol(int col);

    int GetCurrentFrame() const;
    void SetCurrentFrame(int frame);

    int GetTotalFrames() const;
    void SetTotalFrames(int frames);

    int GetZOrder() const;
    void SetZOrder(int z);

    int GetFramesPerStep() const;
    void SetFramesPerStep(int f);

    int GetUsedFrames() const;
    void SetUsedFrames(int f);

    // --- Frame Dir ---
    Game::FrameDirection GetFrameDir() const;
    void SetFrameDir(Game::FrameDirection d);
private:
	std::shared_ptr<Texture> texture = {};
	D3DXVECTOR2 position = {};
    D3DXVECTOR2 scale = {};
    D3DXVECTOR2 center = {};
    D3DXMATRIX matScale;
    RECT renderRect = {};
    D3DCOLOR color = {};
    float rotation = {};
    float spriteWidth = {};
    float spriteHeight = {};
    float frameWidth = {};
    float frameHeight = {};
    bool isVisible = {};
    int ttlRow = {};
    int ttlCol = {};
    int currentFrame = {};
    int ttlFrames = {};
    int zOrder = {};
    int framesPerStep = {};
    int usedFrames = {};
    Game::FrameDirection dir = {};
};