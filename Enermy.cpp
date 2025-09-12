#include "Enermy.h"
#include "SoundManager.h"
#include "Input.h"
#include "GameWnd.h"

Enermy::Enermy(std::shared_ptr<Sprite> sprite, bool active) : GameObject(sprite, active) {
    power = 0.0f;
    velocity = { power, 0 };
    state = Game::AnimationState::Move;
    std::cout << "Power " << power << std::endl;
}

void Enermy::Move() {
    
    auto pos = GetSprite()->GetPosition();

    if (moveDir == MoveDir::Left)
    {
        velocity.x = -fabs(power);
    }
    else {
        velocity.x = fabs(power);
    }

    if (pos.x < 300) {
        moveDir = MoveDir::Right;
        velocity.x = fabs(power);
    }
    if (pos.x >= GameWnd::GetWidth() - GetSprite()->GetSpriteWidth()) {
        moveDir = MoveDir::Left;
        velocity.x = -fabs(power);
    }
    GetSprite()->SetPosition(GetSprite()->GetPosition() + velocity);
}
//
//void Player::RotateLeft() {
//    angle = (angle - rotationSpeed) % 360;
//    GetSprite()->SetRotation(D3DXToRadian(angle));
//}
//
//void Player::RotateRight() {
//    angle = (angle + rotationSpeed) % 360;
//    GetSprite()->SetRotation(D3DXToRadian(angle));
//}
//
//void Player::Decelerate() {
//    velocity *= friction;
//    if (fabs(velocity.x) < 0.01f) velocity.x = 0;
//    if (fabs(velocity.y) < 0.01f) velocity.y = 0;
//    if (velocity.x == 0 && velocity.y == 0) state = Game::AnimationState::Idle;
//}
//
void Enermy::Update() {

    GetSprite()->UpdateAnimation(state);
    Move();
    //force = { 0, 0 };

    //if (Input::KEYDOWN(Input::diKeys, DIK_W))
    //{
    //    Move();
    //}
    //if (Input::KEYDOWN(Input::diKeys, DIK_A))
    //{
    //    RotateLeft();
    //}
    //if (Input::KEYDOWN(Input::diKeys, DIK_S))
    //{
    //    Decelerate();
    //    Game::GetSound().PlayBulletSFX();
    //}

    //if (Input::KEYDOWN(Input::diKeys, DIK_D))
    //{
    //    RotateRight();
    //}

    //acceleration = force / mass;
    //velocity = velocity + acceleration + Game::GetGravity();
    //GetSprite()->SetPosition(GetSprite()->GetPosition() + velocity);
    //if (GetSprite()->GetPosition().y <= 0 ||
    //    GetSprite()->GetPosition().y >= GameWnd::GetHeight() - GetSprite()->GetSpriteHeight())
    //{
    //    velocity.y *= -1;
    //}
    //if (GetSprite()->GetPosition().x <= 0 ||
    //    GetSprite()->GetPosition().x >= GameWnd::GetWidth() - GetSprite()->GetSpriteWidth())
    //{
    //    velocity.x *= -1;
    //}

    GetSprite()->Update();
}

// --- Force ---
const D3DXVECTOR2& Enermy::GetForce() const { return force; }
void Enermy::SetForce(const D3DXVECTOR2& f) { force = f; }

// --- Acceleration ---
const D3DXVECTOR2& Enermy::GetAcceleration() const { return acceleration; }
void Enermy::SetAcceleration(const D3DXVECTOR2& a) { acceleration = a; }

// --- Velocity ---
const D3DXVECTOR2& Enermy::GetVelocity() const { return velocity; }
void Enermy::SetVelocity(const D3DXVECTOR2& v) { velocity = v; }

// --- Power ---
float Enermy::GetPower() const { return power; }
void Enermy::SetPower(float p) {
    power = p * 2; 
    velocity.x = (velocity.x < 0 ? -fabs(power) : fabs(power));
}

// --- Mass ---
float Enermy::GetMass() const { return mass; }
void Enermy::SetMass(float m) { mass = m; }

// --- Friction ---
float Enermy::GetFriction() const { return friction; }
void Enermy::SetFriction(float f) { friction = f; }

// --- Rotation Speed ---
int Enermy::GetRotationSpeed() const { return rotationSpeed; }
void Enermy::SetRotationSpeed(int rs) { rotationSpeed = rs; }

// --- Angle ---
int Enermy::GetAngle() const { return angle; }
void Enermy::SetAngle(int a) { angle = a; }

// --- Animation State ---
Game::AnimationState Enermy::GetState() const { return state; }
void Enermy::SetState(Game::AnimationState s) { state = s; }

Enermy::MoveDir Enermy::GetMoveDir() const { return moveDir; };
void Enermy::SetMoveDir(Enermy::MoveDir m) { moveDir = m; };