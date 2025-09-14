#pragma once
#include <array>
#include <memory>
#include "Scene.h"
#include "Level1UI.h"
#include "Level1Data.h"
#include "Player.h"
#include "Meteor.h"

class UI;
class Texture;
class Sprite;
class CircleSprite;
class GameObject;

class Level1 : public Scene {
public:
	void Init() override;
	void Update(int framesToUpdate) override;
	std::unique_ptr<GameObject>* GetGameObjects() override;
	size_t GetGameObjectsCount() const override;
	UI* GetUI() override;;

	void Resume();
	void Pause();

private:
	std::array<std::unique_ptr<GameObject>, LEVEL1_OBJ_COUNT> gameObjects{};
	std::unique_ptr<Level1UI> ui = std::make_unique<Level1UI>();
	std::shared_ptr<Texture> rockTexture;

	int hp = 200;
	float countdownTime = 2.0f;
	DWORD startTime;
	bool pause = false;
	DWORD lastTime = 0;
	

};

inline Meteor* AsMeteor(GameObject* obj) {
	return dynamic_cast<Meteor*>(obj);
}

inline std::shared_ptr<CircleSprite> AsCircleSprite(const std::shared_ptr<Sprite>& sp) {
	return std::dynamic_pointer_cast<CircleSprite>(sp);
}

inline Player* AsPlayer(GameObject* obj) {
	return dynamic_cast<Player*>(obj);
}