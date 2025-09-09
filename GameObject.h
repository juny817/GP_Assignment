#pragma once
#include <memory>

class Sprite;
class GameObject {
public:
	GameObject(std::shared_ptr<Sprite> sprite, bool active);
	void Load();
	virtual void Update() = 0;
	void Render();
	virtual ~GameObject() = default;

	const std::shared_ptr<Sprite> GetSprite() const;
	bool GetStatus();
	void SetStatus(bool s);
private:
	std::shared_ptr<Sprite> sprite = {};
	bool active = {};
};