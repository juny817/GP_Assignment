#pragma once
#include <memory>
#include "UIComponent.h"

class Label : public UIComponent {
public:
	using UIComponent::UIComponent;
	~Label() override = default;
protected:
	using UIComponent::text;
	using UIComponent::active;
};