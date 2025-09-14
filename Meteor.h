#pragma once
#include "GameObject.h"
#include "Game.h"
#include "Sprite.h"

class Meteor :public GameObject{
public:
    enum class RotationDir {
        LEFT,
        RIGHT
    };
	Meteor(std::shared_ptr<Sprite> sprite, bool active);
	void Move();
	void Update() override;
	~Meteor() override = default;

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

    // --- Rotation Speed ---
    int GetRotationSpeed() const;
    void SetRotationSpeed(int rs);

    // --- Angle ---
    int GetAngle() const;
    void SetAngle(int a);

    RotationDir GetRotationDir() const;
    void SetRotationDir(RotationDir r);

    // ---Helper Function: generate Rotation Direction
    Meteor::RotationDir generateDir() const;
    void RespawnMeteor();
    bool IsOutOfBounds(const D3DXVECTOR2& pos, Sprite* sprite);

private:
    D3DXVECTOR2 force = {};
    D3DXVECTOR2 acceleration = {};
    D3DXVECTOR2 velocity = {};
    float power = {};
    float mass = {};
    int rotationSpeed = {};
    int angle = {};
    RotationDir rotationDir = {};
};

