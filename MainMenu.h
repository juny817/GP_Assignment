#pragma once
#include <array>
#include <memory>
#include "Scene.h"
#include "MainMenuUI.h"

class UI;
class GameObject;
class MainMenu : public Scene {
public:
	void Init() override;
	void Update(int framesToUpdate) override;
	std::unique_ptr<GameObject>* GetGameObjects() override;
	size_t GetGameObjectsCount() const override;
	UI* GetUI() override;
private:
	static const int SIZE = 0;
	std::array<std::unique_ptr<GameObject>, SIZE> gameObjects{};
	std::unique_ptr<MainMenuUI> ui = std::make_unique<MainMenuUI>();
};