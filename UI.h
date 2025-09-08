#pragma once
#include <memory>

class UIComponent;
class UI {
public:
	virtual void Init() = 0;
	virtual void Update() = 0;
	void Render();
	virtual std::unique_ptr<UIComponent>* GetUIComponents() = 0;
	virtual size_t GetUIComponentCount() const = 0;
private:
};