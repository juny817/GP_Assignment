#include "Environment.h"
#include "Input.h"


void Environment::Update() {
	GetSprite()->UpdateAnimation(animationState);
}