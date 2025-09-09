#pragma once
#include "Scene.h"
#include <array>
#include <memory>
#include "Scene.h"
#include "Game2Data.h"
#include "InteractableObject.h"

class Sprite;
class SquareSprite;
class GameObject;
class UI;
class Game2 : public Scene {
public:
	void Init() override;
	void Update(int framesToUpdate) override;
	std::unique_ptr<GameObject>* GetGameObjects() override;
	size_t GetGameObjectsCount() const override;
	UI* GetUI() override;
	inline std::shared_ptr<SquareSprite> AsSquareSprite(const std::shared_ptr<Sprite>& sp) {
		return std::dynamic_pointer_cast<SquareSprite>(sp);
	}
	inline InteractableObject* AsInteractableObject(GameObject* obj) {
		return dynamic_cast<InteractableObject*>(obj);
	}
private:
	std::array<std::unique_ptr<GameObject>, GAME2_OBJ_COUNT> gameObjects{};
};