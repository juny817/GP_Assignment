#pragma once
#include <array>
#include <memory>
#include "Scene.h"
#include "Level1UI.h"
#include "Level1Data.h"
#include "Enermy.h"
#include "Player.h"

class UI;
class Level1 : public Scene {
public:
	void Init() override;
	void Update(int framesToUpdate) override;
	std::unique_ptr<GameObject>* GetGameObjects() override;
	size_t GetGameObjectsCount() const override;
	UI* GetUI() override;
private:
	std::array<std::unique_ptr<GameObject>, LEVEL1_OBJ_COUNT> gameObjects{};
};