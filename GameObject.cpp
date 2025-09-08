#include "GameObject.h"
#include "Sprite.h"

GameObject::GameObject(std::shared_ptr<Sprite> sprite, bool active) : 
	sprite(sprite),
	active(active)
{}

void GameObject::Load() {
	sprite->Load();
}

void GameObject::Render() {
	sprite->Render();
}

const std::shared_ptr<Sprite> GameObject::GetSprite() const { return sprite; }

bool GameObject::GetStatus() { return active; }
void GameObject::SetStatus(bool s) { active = s; }