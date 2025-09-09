#pragma once
#include "GameObject.h"
#include "Game.h"
#include "Sprite.h"

class Player : public GameObject {
public:
    Player(std::shared_ptr<Sprite> sprite, bool active);
    void Move();
    void RotateRight();
    void RotateLeft();
    void Update() override;
    void Decelerate();
    ~Player() override = default;

    // --- Force ---
    const D3DXVECTOR2& GetForce() const;
    void SetForce(const D3DXVECTOR2& f);

    // --- Acceleration ---
    const D3DXVECTOR2& GetAcceleration() const;
    void SetAcceleration(const D3DXVECTOR2& a);

    // --- Velocity ---
    const D3DXVECTOR2& GetVelocity() const;
    void SetVelocity(const D3DXVECTOR2& v);

    // --- Power ---
    float GetPower() const;
    void SetPower(float p);

    // --- Mass ---
    float GetMass() const;
    void SetMass(float m);

    // --- Friction ---
    float GetFriction() const;
    void SetFriction(float f);

    // --- Rotation Speed ---
    int GetRotationSpeed() const;
    void SetRotationSpeed(int rs);

    // --- Angle ---
    int GetAngle() const;
    void SetAngle(int a);

    // --- Animation State ---
    Game::AnimationState GetState() const;
    void SetState(Game::AnimationState s);
private:
    D3DXVECTOR2 force = {};
    D3DXVECTOR2 acceleration = {};
    D3DXVECTOR2 velocity = {};
    float power = {};
    float mass = {};
    float friction = {};
    int rotationSpeed = {};
    int angle = {};
    Game::AnimationState state;
};
