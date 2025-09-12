#pragma once
#include <memory>

class UIComponent;
class UI {
public:
	virtual void Init() = 0;
	virtual void Update() = 0;
	void Render();
	void RenderPanel();
	virtual std::unique_ptr<UIComponent>* GetUIComponents() = 0;
	virtual size_t GetUIComponentCount() const = 0;
	virtual std::unique_ptr<UIComponent>* GetPanelComponents() = 0;
	virtual size_t GetPanelComponentCount() const = 0;
private:
};