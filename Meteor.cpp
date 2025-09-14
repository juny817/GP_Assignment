#include "Meteor.h"
#include "SoundManager.h"
#include "Input.h"
#include "GameWnd.h"

Meteor::Meteor(std::shared_ptr<Sprite> sprite, bool active) : GameObject(sprite, active) 
{
    force = D3DXVECTOR2(0, 0);
    power = 0.0f;
    mass = 0;
    acceleration = D3DXVECTOR2(0, 0);
    velocity = D3DXVECTOR2{ 0, 50 };
    rotationDir = generateDir();
}

void Meteor::Update()
{
    Move();
    GetSprite()->Update();
}

void Meteor::Move() {

    auto pos = GetSprite()->GetPosition();

    if (rotationDir == RotationDir::LEFT) {
        angle -= rotationSpeed;
    }
    else if (rotationDir == RotationDir::RIGHT) {
        angle += rotationSpeed;
    }

    pos += velocity;
    GetSprite()->SetRotation(D3DXToRadian(angle));
    GetSprite()->SetPosition(pos);

    if (pos.y > GameWnd::GetHeight() + GetSprite()->GetFrameHeight() || 
        pos.x > GameWnd::GetWidth() + GetSprite()->GetFrameWidth()) {
        this->SetStatus(false);
    }
    else if (pos.x > GameWnd::GetWidth() + GetSprite()->GetFrameWidth()) {
        this->SetStatus(false);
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

 void Meteor::RespawnMeteor()
 {
     int winWidth = GameWnd::GetWidth();
     int winHeight = GameWnd::GetHeight();

     int randomX = 0;
     if (!GetStatus()) {
         float frameWidth = GetSprite()->GetFrameWidth();
         float frameHeight = GetSprite()->GetFrameHeight();

         if (frameWidth > 0 && frameWidth < winWidth) {
             randomX = rand() % (int)(winWidth - frameWidth);
         }
         else {
             randomX = winWidth / 2;
         }

         float startY = -frameHeight - 50.0f;

         GetSprite()->SetPosition({ (float)randomX, startY });
     }
     else {
         GetSprite()->SetPosition({ winWidth / 2.0f, -150.0f });
     }
     SetStatus(true);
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
    power = p;
    velocity.y = fabs(power);  // Use power directly, not multiplied by 2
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

