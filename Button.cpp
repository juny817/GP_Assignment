#include "Button.h"
#include "Text.h"
#include "SquareSprite.h"

Button::Button(std::unique_ptr<SquareSprite> sprite,
        std::unique_ptr<Text> text,
        bool active) : 
    UIComponent(std::move(text), active),
    sprite(std::move(sprite))
{
    clicked = false;
}

void Button::TriggerAction() {
    if (action) {
        action();
    }
}

void Button::SetAction(Action a) { action = a; }

// Getter
SquareSprite* Button::getSprite() {
    return sprite.get();
}

SquareSprite& Button::getSprite() const {
    return *sprite;
}


bool Button::isClicked() const {
    return clicked;
}

// Setter
void Button::setSprite(std::unique_ptr<SquareSprite> newSprite) {
    sprite = std::move(newSprite);
}

void Button::setClicked(bool clicked) {
    this->clicked = clicked;
}