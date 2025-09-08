#pragma once
#include "Cursor.h"

class SquareSprite;
class ArrowCursor : public Cursor {
public:
	using Cursor::Cursor;
	~ArrowCursor() override = default;
	void Logic(std::unique_ptr<UIComponent>* components, size_t count) override;
	void OnClick(Button* button) override;
private:
};