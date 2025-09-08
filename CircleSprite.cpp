#include "CircleSprite.h"

CircleSprite::CircleSprite (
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
    Sprite(
        texture,
        position,
        scale,
        center,
        renderRect,
        color,
        rotation,
        isVisible,
        currentFrame,
        ttlFrames,
        ttlRow,
        ttlCol,
        zOrder,
        framesPerStep,
        usedFrames
    )
{
    SetSpriteWidth(renderRect.right - renderRect.left);
    SetSpriteHeight(renderRect.bottom - renderRect.top);
    radius = CalcRadius();
};

float CircleSprite::CalcRadius() {
    return sqrt(pow(GetSpriteWidth(), 2) +
        pow(GetSpriteHeight(), 2)) / 2.0f;
}

D3DXVECTOR2 CircleSprite::GetWorldPosCenter() const{
    return { GetPosition().x + GetCenter().x, 
        GetPosition().y + GetCenter().y};
}

bool CircleSprite::CollisionDetector(const CircleSprite& other) const {
    D3DXVECTOR2 diff = this->GetWorldPosCenter() - other.GetWorldPosCenter();
    float distSq = D3DXVec2LengthSq(&diff);
    float rSum = this->GetRadius() + other.GetRadius();
    return distSq <= (rSum * rSum);
}

float CircleSprite::GetRadius() const { return radius; }