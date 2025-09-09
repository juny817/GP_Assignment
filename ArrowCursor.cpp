#include "ArrowCursor.h"
#include "SquareSprite.h"
#include "UIComponent.h"
#include "Text.h"
#include "Graphics.h"
#include "Button.h"
#include "Sprite.h"
#include "Input.h"

void ArrowCursor::Logic(std::unique_ptr<UIComponent>* components, size_t count) {
	
	for (size_t i = 0; i < count; i++)
	{
		auto& component = components[i];
	
		auto text = component->getText();
		
		if (text->GetFontType() == Graphics::FontType::Button)
		{
			if (auto btn = dynamic_cast<Button*>(component.get()))
			{
				auto sprite = btn->getSprite();
				if (this->sprite.get() == sprite) continue;

				if (this->sprite->CollisionDetector(*sprite))
				{
					sprite->SetColor(D3DCOLOR_ARGB(155, 255, 255, 255));
					OnClick(btn);
				}
				else {
					sprite->SetColor(D3DCOLOR_ARGB(255, 255, 255, 255));
				}
			}
		}
		
		
	}
	
}

void ArrowCursor::OnClick(Button* button) {
	if (Input::MOUSEDOWN(Input::mouseState, 0))
	{
		button->TriggerAction();
	}
}