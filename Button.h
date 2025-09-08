#pragma once
#include <memory>
#include <functional>
#include "UIComponent.h"

class Text;
class SquareSprite;
class Button : public UIComponent{
public:
    Button(std::unique_ptr<SquareSprite> sprite,
        std::unique_ptr<Text> text,
        bool active = true
    );

    using Action = std::function<void()>;

    void TriggerAction();
    void SetAction(Action a);

    ~Button() override = default;

    // Getter
    SquareSprite* getSprite();
    SquareSprite& getSprite() const;
    bool isClicked() const;

    // Setter
    void setSprite(std::unique_ptr<SquareSprite> newSprite);
    void setClicked(bool clicked);
private:
	std::unique_ptr<SquareSprite> sprite = {};
	bool clicked = {};
    Action action = {};
};