#include "SquareSprite.h"

RECT SquareSprite::GetCollisionRect() const {
	RECT rect;
	rect.left = GetPosition().x;
	rect.top = GetPosition().y;
	rect.right = GetPosition().x + GetSpriteWidth();
	rect.bottom = GetPosition().y + GetSpriteHeight();
	return rect;
}

bool SquareSprite::CollisionDetector(const SquareSprite& other) const {
	RECT A = this->GetCollisionRect();
	RECT B = other.GetCollisionRect();
	if (A.top > B.bottom) return false;
	if (A.bottom < B.top) return false;
	if (A.left > B.right) return false;
	if (A.right < B.left) return false;
	return true;
}