#pragma once
#include "Scene.h"
#include <array>
#include <memory>
#include "Scene.h"
#include "Game2Data.h"
#include "InteractableObject.h"
#include "Game2UI.h"
#include "Enermy.h"

class Texture;
class Sprite;
class SquareSprite;
class GameObject;
class UI;
class Game2 : public Scene {
public:
	enum class Difficulty {
		Tutorial,
		Easy,
		Medium,
		Hard,
		Count
	};
	void Init() override;
	void Update(int framesToUpdate) override;
	std::unique_ptr<GameObject>* GetGameObjects() override;
	size_t GetGameObjectsCount() const override;
	UI* GetUI() override;

	std::string ToString(Difficulty d) {
		switch (d) {
		case Difficulty::Tutorial: return "Tutorial";
		case Difficulty::Easy:     return "Easy";
		case Difficulty::Medium:   return "Medium";
		case Difficulty::Hard:     return "Hard";
		case Difficulty::Count: return "Count";
		}
		return "Unknown";
	}
	void Resume();
	void Pause();
	void EasyLevel();
	void MediumLevel();
	void HardLevel();
	void RandomEnermyPos(Enermy* enermy);
private:
	std::array<std::unique_ptr<GameObject>, GAME2_OBJ_COUNT> gameObjects{};
	std::unique_ptr<Game2UI> ui = std::make_unique<Game2UI>();

	std::shared_ptr<Texture> blueSlimeTexture;
	std::shared_ptr<Texture> greenSlimeTexture;
	std::shared_ptr<Texture> redSlimeTexture;

	int boxLeft = 5;
	int enermyLeft = 3;
	int randomNum = {};

	Difficulty difficulty = Difficulty::Easy;
	
	bool completeTutorial = false;
	bool changeDifficulty = false;
	bool boxHit = false;
	bool enermyHit = false;
	bool pause = false;
	bool gameLost = false;
	bool gameWin = false;
	bool stageWin = false;
};

inline std::shared_ptr<SquareSprite> AsSquareSprite(const std::shared_ptr<Sprite>& sp) {
	return std::dynamic_pointer_cast<SquareSprite>(sp);
}

inline InteractableObject* AsInteractableObject(GameObject* obj) {
	return dynamic_cast<InteractableObject*>(obj);
}

inline Enermy* AsEnermy(GameObject* obj) {
	return dynamic_cast<Enermy*>(obj);
}

inline Game2::Difficulty& operator++(Game2::Difficulty& d) {
	d = static_cast<Game2::Difficulty>((static_cast<int>(d) + 1) % static_cast<int>(Game2::Difficulty::Count));
	return d;
}

inline Game2::Difficulty operator++(Game2::Difficulty& d, int) {
	Game2::Difficulty old = d;
	d = static_cast<Game2::Difficulty>((static_cast<int>(d) + 1) % static_cast<int>(Game2::Difficulty::Count));
	return old;
}