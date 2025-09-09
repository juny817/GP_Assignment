#include "InteractableObject.h"
#include "Input.h"
#include <iostream>
#include "Game.h"

void InteractableObject::Update() {

    if (GetSprite()->GetCurrentFrame() == GetSprite()->GetTotalFrames() - 1)
    {
        GetSprite()->UpdateAnimation(animationState);
        Reset();
    }
    else
    {
        GetSprite()->UpdateAnimation(animationState);
        if (animationState == Game::AnimationState::Move)
        {
            GetSprite()->SetRotation(0.0f);
        }
    }
    force = { 0, 0 };

    if (state == State::Aiming) {
        float tempAngle = angle;
        if (Input::KEYDOWN(Input::diKeys, DIK_A)) {
            power -= 1.0f; 
            std::cout << "Power: " << power << std::endl;
        }
        if (Input::KEYDOWN(Input::diKeys, DIK_D)) {
            power += 1.0f; 
            std::cout << "Power: " << power << std::endl;
        }

        if (power < 0) power = 0;
        if (power > 10) power = 10;

        if (Input::KEYDOWN(Input::diKeys, DIK_W)) {
            tempAngle += 1;
            std::cout << "Angle: " << angle << std::endl;
        }
        if (Input::KEYDOWN(Input::diKeys, DIK_S)) {
            tempAngle -= 1;
            std::cout << "Angle: " << angle << std::endl;
        }

        if (tempAngle < 0) tempAngle = 0;
        if (tempAngle > 180) tempAngle = 180;

        if (tempAngle != angle)
        {
            angle = tempAngle;
            float rad = D3DXToRadian(tempAngle);
            GetSprite()->SetRotation(rad);
        }

        if (Input::KEYDOWN(Input::diKeys, DIK_RETURN)) {
            std::cout << "Enter pressed" << std::endl;
            Fire();
        }
        
    }
    else if (state == State::Fired) {
        
        velocity += acceleration + D3DXVECTOR2{0, 1};
        GetSprite()->SetPosition(GetSprite()->GetPosition() + velocity);
        Decelerate();
    }
	GetSprite()->Update();
}

void InteractableObject::Fire() {
    state = State::Fired;
    float rad = D3DXToRadian(angle);
    force.x = sin(rad) * power;
    force.y = -cos(rad) * power;
    acceleration = force / mass;
}

void InteractableObject::Stop() {
    animationState = Game::AnimationState::Move;
    state = State::Aiming;
    force = { 0.0f, 0.0f };
    acceleration = { 0.0f, 0.0f };
    velocity = { 0.0f, 0.0f };
    power = 0;
    angle = 0;
    //GetSprite()->SetRotation(0.0f);
    GetSprite()->SetUsedFrames(GetSprite()->GetTotalFrames());
}

void InteractableObject::Decelerate() {
    velocity *= friction;
    if (fabs(velocity.x) < 0.01f) velocity.x = 0;
    if (fabs(velocity.y) < 0.01f) velocity.y = 0;
    if (velocity.x == 0 && velocity.y == 0) state = State::Aiming;
}

void InteractableObject::Reset() {
    GetSprite()->SetUsedFrames(1);
    animationState = Game::AnimationState::Idle;
    GetSprite()->SetPosition({ 0, 300 });
    GetSprite()->SetRotation(0.0f);
}

// --- Animation State ---
Game::AnimationState InteractableObject::GetAnimationState() const { return animationState; }
void InteractableObject::SetAnimationState(Game::AnimationState s) { animationState = s; }

InteractableObject::State InteractableObject::GetState() {
    return state;
}

void InteractableObject::SetState(InteractableObject::State s) { state = s; }
