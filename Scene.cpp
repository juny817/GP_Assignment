#include "Scene.h"
#include "Graphics.h"
#include "UI.h"
#include "Game.h"
#include "SquareSprite.h"
#include "Cursor.h"

void Scene::Render() {
	auto d3dDevice = Graphics::GetDevice();
	auto spriteBrush = Graphics::GetSpriteBrush();
	d3dDevice->Clear(0, NULL, D3DCLEAR_TARGET, D3DCOLOR_XRGB(0, 0, 0), 1.0f, 0);

	d3dDevice->BeginScene();

	if (spriteBrush)
	{
		spriteBrush->Begin(D3DXSPRITE_ALPHABLEND);
		spriteBrush->SetTransform(&Graphics::GetIdentityMatrix());

		if (backGround)
		{
			backGround->Render();
		}

		spriteBrush->SetTransform(&Graphics::GetIdentityMatrix());
		auto ui = GetUI();
		if (ui)
		{
			ui->Render();
		}

		auto objs = GetGameObjects();
		if (objs) {
			for (size_t i = 0; i < GetGameObjectsCount(); ++i) {
				if (objs[i] && objs[i]->GetStatus())
					objs[i]->Render();
			}
		}

		if (Game::GetCursor() && Game::GetCursor()->GetStatus())
		{
			Game::GetCursor()->Render();
		}

		spriteBrush->End();
	}

	d3dDevice->EndScene();

	d3dDevice->Present(NULL, NULL, NULL, NULL);
}

Scene::~Scene() {}



