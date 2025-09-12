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
    void PlayAnimation();
    void Decelerate();
    void StopAnimation();
    ~InteractableObject() override = default;
    void SetState(State s);
    State GetState();
    Game::AnimationState GetAnimationState() const;
    void SetAnimationState(Game::AnimationState s);
    void ResetRotation();

    // --- Force ---
    const D3DXVECTOR2& getForce() const { return force; }
    void setForce(const D3DXVECTOR2& f) { force = f; }

    // --- Acceleration ---
    const D3DXVECTOR2& getAcceleration() const { return acceleration; }
    void setAcceleration(const D3DXVECTOR2& a) { acceleration = a; }

    // --- Velocity ---
    const D3DXVECTOR2& getVelocity() const { return velocity; }
    void setVelocity(const D3DXVECTOR2& v) { velocity = v; }

    // --- Power ---
    float getPower() const { return power; }
    void setPower(float p) { power = p; }

    // --- Mass ---
    float getMass() const { return mass; }
    void setMass(float m) { mass = m; }

    // --- Friction ---
    float getFriction() const { return friction; }
    void setFriction(float f) { friction = f; }

    // --- Rotation Speed ---
    int getRotationSpeed() const { return rotationSpeed; }
    void setRotationSpeed(int rs) { rotationSpeed = rs; }

    // --- Angle ---
    int getAngle() const { return angle; }
    void setAngle(int a) { angle = a; }

    // --- Time Step ---
    float getTimeStep() const { return timeStep; }
    void setTimeStep(float ts) { timeStep = ts; }

    // --- Max Time ---
    float getMaxTime() const { return maxTime; }
    void setMaxTime(float mt) { maxTime = mt; }

    float getMovable() const { return movable; }
    void setMovable(float m) { movable = m; }
private:
    D3DXVECTOR2 force = { 0.0f, 0.0f };        
    D3DXVECTOR2 acceleration = { 0, 0 };
    D3DXVECTOR2 velocity = { 0.0f, 0.0f };     

    float power = 0;        
    float mass = 1;         
    float friction = 0.9f;    
    int rotationSpeed = 5;    
    int angle = 0;  
    float timeStep = 1.0f / Game::GetFPS();
    float maxTime = 5.0f;
    float radian = {};
    float tempAngle = {};

    bool movable = false;

    State state = State::Aiming;
    Game::AnimationState animationState = Game::AnimationState::Idle;
};
