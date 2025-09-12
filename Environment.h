#pragma once
#include "GameObject.h"
#include "Game.h"
#include "Sprite.h"

class Environment : public GameObject {
public:
    using GameObject::GameObject;
    void Update() override;
    ~Environment() override = default;
private:
    Game::AnimationState animationState = Game::AnimationState::Move;
};
