#include "Sprite.h"
#include "Graphics.h"
#include <iostream>

Sprite::Sprite(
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
) :
    texture(texture),
    position(position),
    scale(scale),
    center(center),
    renderRect(renderRect),
    color(color),
    rotation(rotation),
    isVisible(isVisible),
    currentFrame(currentFrame),
    ttlFrames(ttlFrames),
    ttlRow(ttlRow),
    ttlCol(ttlCol),
    zOrder(zOrder),
    framesPerStep(framesPerStep),
    usedFrames(usedFrames)
{
    spriteWidth = renderRect.right - renderRect.left;
    spriteHeight = renderRect.bottom - renderRect.top;
};

void Sprite::Load() {
    texture->Load();
    D3DXMatrixTransformation2D(
        &matScale,
        &center,
        0.0f,
        &scale,
        &center,
        rotation,
        &position
    );
}

void Sprite::Update() {
    D3DXMatrixTransformation2D(
        &matScale,
        &center,
        0.0f,
        &scale,
        &center,
        rotation,
        &position
    );
}

void Sprite::Render() {
    if (!isVisible) return;
    Graphics::GetSpriteBrush()->SetTransform(&matScale);
    Graphics::GetSpriteBrush()->Draw(
        texture->GetD3DTexture(),
        &renderRect,
        NULL,
        NULL,
        color
    );
}

void Sprite::UpdateAnimation(Game::AnimationState state) {
    if (usedFrames == 0) return;
    currentFrame = ((Game::GetGlobalFrame() / framesPerStep) % usedFrames ) * static_cast<int>(state);
    RECT rect = Game::CalcFrameRect(
        currentFrame,
        ttlCol,
        ttlRow,
        GetTexture()->GetTextureWidth(),
        GetTexture()->GetTextureHeight(),
        dir
    );
    renderRect = rect;
}

// Texture
std::shared_ptr<Texture> Sprite::GetTexture() const { return texture; }
void Sprite::SetTexture(const std::shared_ptr<Texture>& tex) { texture = tex; }

// Position
const D3DXVECTOR2& Sprite::GetPosition() const { return position; }
void Sprite::SetPosition(const D3DXVECTOR2& pos) { position = pos; }

// Scale
const D3DXVECTOR2& Sprite::GetScale() const { return scale; }
void Sprite::SetScale(const D3DXVECTOR2& scl) { scale = scl; }

// Center
const D3DXVECTOR2& Sprite::GetCenter() const { return center; }
void Sprite::SetCenter(const D3DXVECTOR2& ctr) { center = ctr; }

// Scale Matrix
D3DXMATRIX& Sprite::GetScaleMatrix() { return matScale; }
void Sprite::SetScaleMatrix(const D3DXMATRIX& mat) { matScale = mat; }

// Render Rect
RECT Sprite::GetRenderRect() const { return renderRect; }
void Sprite::SetRenderRect(const RECT& rect) { renderRect = rect; }

// Color
D3DCOLOR Sprite::GetColor() const { return color; }
void Sprite::SetColor(D3DCOLOR col) { color = col; }

// Rotation
float Sprite::GetRotation() const { return rotation; }
void Sprite::SetRotation(float rot) { rotation = rot; }

// Sprite Width
float Sprite::GetSpriteWidth() const { return spriteWidth; }
void Sprite::SetSpriteWidth(float w) { spriteWidth = w; }

// Sprite Height
float Sprite::GetSpriteHeight() const { return spriteHeight; }
void Sprite::SetSpriteHeight(float h) { spriteHeight = h; }

// Frame Width
float Sprite::GetFrameWidth() const { return frameWidth; }
void Sprite::SetFrameWidth(float w) { frameWidth = w; }

// Frame Height
float Sprite::GetFrameHeight() const { return frameHeight; }
void Sprite::SetFrameHeight(float h) { frameHeight = h; }

// Visible
bool Sprite::IsVisible() const { return isVisible; }
void Sprite::SetVisible(bool visible) { isVisible = visible; }

// Total Row
int Sprite::GetTotalRow() const { return ttlRow; }
void Sprite::SetTotalRow(int row) { ttlRow = row; }

// Total Col
int Sprite::GetTotalCol() const { return ttlCol; }
void Sprite::SetTotalCol(int col) { ttlCol = col; }

// Current Frame
int Sprite::GetCurrentFrame() const { return currentFrame; }
void Sprite::SetCurrentFrame(int frame) { currentFrame = frame; }

// Total Frames
int Sprite::GetTotalFrames() const { return ttlFrames; }
void Sprite::SetTotalFrames(int frames) { ttlFrames = frames; }

// Z-Order
int Sprite::GetZOrder() const { return zOrder; }
void Sprite::SetZOrder(int z) { zOrder = z; }

// Animation Speed
int Sprite::GetFramesPerStep() const { return framesPerStep; }
void Sprite::SetFramesPerStep(int f) { framesPerStep = f; }

// Frames for animation
int Sprite::GetUsedFrames() const { return usedFrames; }
void Sprite::SetUsedFrames(int f) { usedFrames = f; }

// --- Frame Direction ---
Game::FrameDirection Sprite::GetFrameDir() const { return dir; }
void Sprite::SetFrameDir(Game::FrameDirection d) { dir = d; }