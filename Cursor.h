#pragma once
#include <memory>

class Button;
class UIComponent;
class SquareSprite;
class Cursor {
public:
	Cursor(std::shared_ptr<SquareSprite> sprite, bool active);
	void Load();
	void Update();
	virtual void Logic(std::unique_ptr<UIComponent>* components, size_t count) = 0;
	void Render();
	virtual ~Cursor() = default;
	virtual void OnClick(Button* button) = 0;

	const std::shared_ptr<SquareSprite> GetSprite() const;
	bool GetStatus();
	void SetStatus(bool s);
protected:
	std::shared_ptr<SquareSprite> sprite = {};
	bool active = {};
};