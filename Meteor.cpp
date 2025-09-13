#include "Meteor.h"
#include "SoundManager.h"
#include "Input.h"
#include "GameWnd.h"

Meteor::Meteor(std::shared_ptr<Sprite> sprite, bool active) : GameObject(sprite, active) 
{
    power = 0.0f;
    velocity = { 0, power };
    rotationDir = generateDir();
}

void Meteor::Update()
{
    Move();
}

void Meteor::Move() {

    auto pos = GetSprite()->GetPosition();
    pos.y++;
    if (rotationDir == RotationDir::LEFT) {
        angle--;
    }
    else if (rotationDir == RotationDir::RIGHT) {
        angle++;
    }
    GetSprite()->SetRotation(D3DXToRadian(angle));
    GetSprite()->SetPosition(GetSprite()->GetPosition() + velocity);

    if (pos.y < -GetSprite()->GetFrameHeight() || pos.y > GameWnd::GetHeight() + GetSprite()->GetFrameHeight()) {
        this->~Meteor();
    }
}

 Meteor::RotationDir Meteor::generateDir() const
{
    int rotationSide = rand() % 2;
    RotationDir rotDir = {};
    switch (rotationSide)
    {
    case 0:
        rotDir = RotationDir::LEFT;
        break;
    case 1:
        rotDir = RotationDir::RIGHT;
        break;
    default:
        break;
    }

    return rotDir;
}
// --- Force ---
const D3DXVECTOR2& Meteor::GetForce() const { return force; }
void Meteor::SetForce(const D3DXVECTOR2& f) { force = f; }

// --- Acceleration ---
const D3DXVECTOR2& Meteor::GetAcceleration() const { return acceleration; }
void Meteor::SetAcceleration(const D3DXVECTOR2& a) { acceleration = a; }

// --- Velocity ---
const D3DXVECTOR2& Meteor::GetVelocity() const { return velocity; }
void Meteor::SetVelocity(const D3DXVECTOR2& v) { velocity = v; }

// --- Power ---
float Meteor::GetPower() const { return power; }
void Meteor::SetPower(float p) {
    power = p * 2;
    velocity.y = -fabs(power);
}

// --- Mass ---
float Meteor::GetMass() const { return mass; }
void Meteor::SetMass(float m) { mass = m; }

// --- Rotation Speed ---
int Meteor::GetRotationSpeed() const { return rotationSpeed; }
void Meteor::SetRotationSpeed(int rs) { rotationSpeed = rs; }

// --- Angle ---
int Meteor::GetAngle() const { return angle; }
void Meteor::SetAngle(int a) { angle = a; }

void Meteor::SetRotationDir(Meteor::RotationDir r) {rotationDir = r;}

Meteor::RotationDir Meteor::GetRotationDir() const {return rotationDir;}

