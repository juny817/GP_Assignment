#pragma once
#include <array>
#include <memory>
#include "Scene.h"
#include "GameOverUILevel1.h"

class UI;
class GameObject;
class GameOverLevel1 : public Scene {
public:
	void Init() override;
	void Update(int framesToUpdate) override;
	std::unique_ptr<GameObject>* GetGameObjects() override;
	size_t GetGameObjectsCount() const override;
	UI* GetUI() override;
private:
	static const int SIZE = 0;
	std::array<std::unique_ptr<GameObject>, SIZE> gameObjects{};
	std::unique_ptr<GameOverUILevel1> ui = std::make_unique<GameOverUILevel1>();
};