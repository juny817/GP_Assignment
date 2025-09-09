#include "SquareSprite.h"
#include <iostream>

RECT SquareSprite::GetCollisionRect() const {
	RECT rect;
	rect.left = GetPosition().x;
	rect.top = GetPosition().y;
	rect.right = GetPosition().x + GetFrameWidth();
	rect.bottom = GetPosition().y + GetFrameHeight();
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

bool SquareSprite::CollisionDetector(const std::shared_ptr<SquareSprite>& other) const {
	return other ? CollisionDetector(*other) : false;
}
