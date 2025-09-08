#pragma once
#include "Sprite.h"

class CircleSprite : public Sprite {
public:
	CircleSprite(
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

    ~CircleSprite() override = default;

    float CalcRadius();
    bool CollisionDetector(const CircleSprite& other) const;
    D3DXVECTOR2 GetWorldPosCenter() const;

    float GetRadius() const;
private:
    float radius = {};
};