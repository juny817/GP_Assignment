#pragma once
#include <memory>

class Text;
class UIComponent {
public:
    UIComponent(std::unique_ptr<Text> text, bool active);
    virtual ~UIComponent() = default;
    // Getter
    Text* getText() const;
    bool isActive() const;

    // Setter
    void setText(std::unique_ptr<Text> newText);
    void setActive(bool active);
protected:
    std::unique_ptr<Text> text = {};
    bool active = {};
};