#include "Player.h"
#include "SoundManager.h"
#include "Input.h"
#include "GameWnd.h"

Player::Player(std::shared_ptr<Sprite> sprite, bool active) : GameObject(sprite, active) {
    force = D3DXVECTOR2(0, 0);
    power = 1.0f;
    mass = 10;
    acceleration = D3DXVECTOR2(0, 0);
    velocity = { 0, 0 };
    rotationSpeed = 5;
    angle = 0;
    friction = 0.9;
    state = Game::AnimationState::Idle;
}

void Player::Move() {
    state = Game::AnimationState::Move;
    force.x = sin(GetSprite()->GetRotation()) * power;
    force.y = -cos(GetSprite()->GetRotation()) * power;
}

void Player::RotateLeft() {
    angle = (angle - rotationSpeed) % 360;
    GetSprite()->SetRotation(D3DXToRadian(angle));
}

void Player::RotateRight() {
    angle = (angle + rotationSpeed) % 360;
    GetSprite()->SetRotation(D3DXToRadian(angle));
}

void Player::Decelerate() {
    velocity *= friction;
    if (fabs(velocity.x) < 0.01f) velocity.x = 0;
    if (fabs(velocity.y) < 0.01f) velocity.y = 0;
    if (velocity.x == 0 && velocity.y == 0) state = Game::AnimationState::Idle;
}

void Player::Update() {

    GetSprite()->UpdateAnimation(state);

    force = { 0, 0 };

    if (Input::KEYDOWN(Input::diKeys, DIK_W))
    {
        Move();
    }
    if (Input::KEYDOWN(Input::diKeys, DIK_A))
    {
        RotateLeft();
    }
    if (Input::KEYDOWN(Input::diKeys, DIK_S))
    {
        Decelerate();
        Game::GetSound().PlayBulletSFX();
    }
    
    if (Input::KEYDOWN(Input::diKeys, DIK_D))
    {
        RotateRight();
    }

    acceleration = force / mass;
    velocity = velocity + acceleration + Game::GetGravity();
    GetSprite()->SetPosition(GetSprite()->GetPosition() + velocity);
    if (GetSprite()->GetPosition().y <= 0 || 
        GetSprite()->GetPosition().y >= GameWnd::GetHeight() - GetSprite()->GetSpriteHeight())
    {
        velocity.y *= -1;
    }
    if (GetSprite()->GetPosition().x <= 0 || 
        GetSprite()->GetPosition().x >= GameWnd::GetWidth() - GetSprite()->GetSpriteWidth())
    {
        velocity.x *= -1;
    }

    GetSprite()->Update();

    /*D3DXMatrixTransformation2D(
        &GetSprite()->GetScaleMatrix(),
        nullptr,
        0.0f,
        &GetSprite()->GetScale(),
        &GetSprite()->GetCenter(),
        GetSprite()->GetRotation(),
        &GetSprite()->GetPosition()
    );*/
}

// --- Force ---
const D3DXVECTOR2& Player::GetForce() const { return force; }
void Player::SetForce(const D3DXVECTOR2& f) { force = f; }

// --- Acceleration ---
const D3DXVECTOR2& Player::GetAcceleration() const { return acceleration; }
void Player::SetAcceleration(const D3DXVECTOR2& a) { acceleration = a; }

// --- Velocity ---
const D3DXVECTOR2& Player::GetVelocity() const { return velocity; }
void Player::SetVelocity(const D3DXVECTOR2& v) { velocity = v; }

// --- Power ---
float Player::GetPower() const { return power; }
void Player::SetPower(float p) { power = p; }

// --- Mass ---
float Player::GetMass() const { return mass; }
void Player::SetMass(float m) { mass = m; }

// --- Friction ---
float Player::GetFriction() const { return friction; }
void Player::SetFriction(float f) { friction = f; }

// --- Rotation Speed ---
int Player::GetRotationSpeed() const { return rotationSpeed; }
void Player::SetRotationSpeed(int rs) { rotationSpeed = rs; }

// --- Angle ---
int Player::GetAngle() const { return angle; }
void Player::SetAngle(int a) { angle = a; }

//// --- Animation State ---
Game::AnimationState Player::GetState() const { return state; }
void Player::SetState(Game::AnimationState s) { state = s; }