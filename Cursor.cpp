#include "Cursor.h"
#include "SquareSprite.h"
#include "UIComponent.h"
#include "Button.h"

Cursor::Cursor(std::shared_ptr<SquareSprite> sprite, bool active) :
	sprite(sprite),
	active(active)
{}

void Cursor::Load() {
	sprite->Load();
}

void Cursor::Render() {
	sprite->Render();
}

void Cursor::Update() {
	sprite->Update();
}

const std::shared_ptr<SquareSprite> Cursor::GetSprite() const { return sprite; }

bool Cursor::GetStatus() { return active; }
void Cursor::SetStatus(bool s) { active = s; }