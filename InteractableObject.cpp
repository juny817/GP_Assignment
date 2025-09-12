#include "InteractableObject.h"
#include "Input.h"
#include <iostream>
#include "Game.h"
#include "GameWnd.h"

void InteractableObject::Update() {
    if (GetSprite()->GetCurrentFrame() == GetSprite()->GetTotalFrames() - 1 && movable)
    {
        StopAnimation();
    }
    GetSprite()->UpdateAnimation(animationState);

    if (state == State::Aiming) {

        if (Input::KEYDOWN(Input::diKeys, DIK_W)) {
            tempAngle++;
        }
        if (Input::KEYDOWN(Input::diKeys, DIK_S)) {
            tempAngle--;
        }

        if (tempAngle < 0) tempAngle += 360;
        if (tempAngle >= 360) tempAngle -= 360;

        if (!((tempAngle >= 0 && tempAngle <= 90) || (tempAngle >= 270 && tempAngle < 360))) {
            if (tempAngle > 90 && tempAngle < 180) tempAngle = 90;
            if (tempAngle > 180 && tempAngle < 270) tempAngle = 270;
        }

        if (tempAngle != angle)
        {
            angle = tempAngle;
            radian = D3DXToRadian(tempAngle);
            radian = -radian;
            GetSprite()->SetRotation(radian);
        }

        if (movable)
        {
           if (Input::KEYDOWN(Input::diKeys, DIK_A)) {
                power -= 0.2f;
            }
            if (Input::KEYDOWN(Input::diKeys, DIK_D)) {
                power += 0.2f;
            }

            if (power < 0) power = 0;
            if (power > 18) power = 18;

            if (Input::KEYDOWN(Input::diKeys, DIK_UP)) {
                mass += 0.2f;
            }
            if (Input::KEYDOWN(Input::diKeys, DIK_DOWN)) {
                mass -= 0.2f;
            }

            if (mass < 1) mass = 1;
            if (mass > 3) mass = 3;

            if (Input::KEYDOWN(Input::diKeys, DIK_RETURN))
            {
               
                velocity.x = cos(radian) * power / mass;
                velocity.y = sin(radian) * power / mass;
                state = State::Fired;
            }
        }

    }
    else if (state == State::Fired && animationState != Game::AnimationState::Move)
    {
        Fire();
    }
    
	GetSprite()->Update();
}

void InteractableObject::Fire() {
    if (state != State::Fired) return;

    acceleration = { 0, 0.15 };

    velocity += acceleration;

    GetSprite()->SetPosition(GetSprite()->GetPosition() + velocity);

    if (GetSprite()->GetPosition().y <= 0)
    {
        velocity.y *= -1;
    }
    if (GetSprite()->GetPosition().x <= 0 ||
        GetSprite()->GetPosition().x >= GameWnd::GetWidth() - GetSprite()->GetSpriteWidth())
    {
        velocity.x *= -1;
    }
}

void InteractableObject::PlayAnimation() {
    if (movable)
    {
        animationState = Game::AnimationState::Move;
        GetSprite()->SetUsedFrames(GetSprite()->GetTotalFrames());
        force = {0, 0};
        acceleration = {0, 0};
        velocity = {0, 0};
        power = 0;
        mass = 1;
    }
    ResetRotation();
}

void InteractableObject::Decelerate() {
    velocity *= friction;
    if (fabs(velocity.x) < 0.01f) velocity.x = 0;
    if (fabs(velocity.y) < 0.01f) velocity.y = 0;
    if (velocity.x == 0 && velocity.y == 0) state = State::Aiming;
}

void InteractableObject::StopAnimation() {

    if (movable)
    {
        state = State::Aiming;
        animationState = Game::AnimationState::Idle;
        GetSprite()->SetPosition({ 140,400 });
        GetSprite()->SetUsedFrames(1);
    }
    ResetRotation();
}

void InteractableObject::ResetRotation() {
    angle = 0;
    tempAngle = 0;
    radian = D3DXToRadian(angle);
    GetSprite()->SetRotation(radian);
}

// --- Animation State ---
Game::AnimationState InteractableObject::GetAnimationState() const { return animationState; }
void InteractableObject::SetAnimationState(Game::AnimationState s) { animationState = s; }

InteractableObject::State InteractableObject::GetState() {
    return state;
}

void InteractableObject::SetState(InteractableObject::State s) { state = s; }
