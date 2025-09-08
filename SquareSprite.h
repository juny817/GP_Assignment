#pragma once
#include "Sprite.h"

class SquareSprite : public Sprite {
public:
	using Sprite::Sprite;
	RECT GetCollisionRect() const;
	bool CollisionDetector(const SquareSprite& other) const;
	~SquareSprite() override = default;
private:
};