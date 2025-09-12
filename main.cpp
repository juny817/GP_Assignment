#pragma region Pre-Processor

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#ifndef DIRECTINPUT_VERSION
#define DIRECTINPUT_VERSION 0x0800
#endif // !DIRECTINPUT_VERSION

#pragma once
#include <Windows.h>
#include <ctime>
#include "Program.h"
#include "Game.h"
#include "Input.h"

#pragma comment (lib, "d3d9.lib")
#pragma comment (lib, "d3dx9.lib")
#pragma comment (lib, "dinput8.lib")
#pragma comment (lib, "dxguid.lib")

#pragma endregion

#pragma region Global Variables

#pragma endregion

#pragma region Function Prototypes

LRESULT CALLBACK WindowProcedure(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

bool WindowIsRunning();

#pragma endregion

#pragma region WinMain

int main(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {

	if (!Program::InitProgram(WindowProcedure))
	{
		Program::ShutDownProgram();
		return 1;
	}

	std::srand(static_cast<unsigned>(std::time(nullptr)));

	while (WindowIsRunning())
	{
		Input::Update();
		Game::ProcessStateChange();
		Game::Update();
		Game::Render();
	}

	Program::ShutDownProgram();
	return 0;
}

#pragma endregion

#pragma region Window Procedure

LRESULT CALLBACK WindowProcedure(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	switch (message)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	case WM_KEYDOWN:
		switch (wParam)
		{
		case VK_F2:
			break;
		default:
			break;
		}
		break;
	case WM_ACTIVATE:
		if (LOWORD(wParam) != WA_INACTIVE) {
			Input::AcquireDevices();
		}
		else {
			Input::UnacquireDevices();
		}
		break;
	case WM_TIMER:
		break;
	case WM_SETCURSOR:
		break;
	case WM_LBUTTONDOWN:
		
		break;
	case WM_RBUTTONDOWN:
		
		break;
	case WM_MOUSEMOVE:
		break;
	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
		break;
	}
	return 0;
}

#pragma endregion

#pragma region Functions Definition

bool WindowIsRunning() {

	MSG msg;
	ZeroMemory(&msg, sizeof(msg));

	while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
	{
		if (msg.message == WM_QUIT) return false;

		TranslateMessage(&msg);

		DispatchMessage(&msg);
	}

	return true;
}

#pragma endregion
