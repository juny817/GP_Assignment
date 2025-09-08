#include "UIComponent.h"
#include "Text.h"

UIComponent::UIComponent(std::unique_ptr<Text> text, bool active) :
    text(std::move(text)),
    active(active)
{}

// Getter
Text* UIComponent::getText() const {
    return text.get();
}

bool UIComponent::isActive() const {
    return active;
}

// Setter
void UIComponent::setText(std::unique_ptr<Text> newText) {
    text = std::move(newText);
}

void UIComponent::setActive(bool active) {
    this->active = active;
}