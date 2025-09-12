#pragma once
#include <array>
#include <memory>
#include "GameObject.h"
#include "Text.h"

class UI;
class SquareSprite;
class Scene
{
public:
	virtual void Init() = 0;
	virtual void Update(int framesToUpdate) = 0;
	void Render();
	virtual ~Scene();
	virtual std::unique_ptr<GameObject>* GetGameObjects() = 0;
	virtual size_t GetGameObjectsCount() const = 0;
	virtual UI* GetUI() = 0;
private:
protected:
	std::unique_ptr<SquareSprite> backGround{};
	std::unique_ptr<SquareSprite> panel{};
};