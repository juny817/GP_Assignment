#pragma once
#include "GameObject.h"
#include "Game.h"
#include "Sprite.h"

class InteractableObject : public GameObject {
public:
    enum class State {
        Aiming,
        Fired
    };
    using GameObject::GameObject;
    void Update() override;
    void Fire();
    void Stop();
    void Decelerate();
    void Reset();
    ~InteractableObject() override = default;
    void SetState(State s);
    State GetState();
    Game::AnimationState GetAnimationState() const;
    void SetAnimationState(Game::AnimationState s);
private:
    D3DXVECTOR2 force = { 0.0f, 0.0f };        
    D3DXVECTOR2 acceleration = { 0.0f, 0.0f };
    D3DXVECTOR2 velocity = { 0.0f, 0.0f };     

    float power = 1.0f;        
    float mass = 10.0f;         
    float friction = 0.9f;    
    int rotationSpeed = 5;    
    int angle = 0;            

    State state = State::Aiming;
    Game::AnimationState animationState = Game::AnimationState::Idle;
};
