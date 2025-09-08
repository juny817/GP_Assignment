#include "Input.h"
#include <algorithm>
#include "GameWnd.h"
#include "Game.h"
#include "Cursor.h"
#include "SquareSprite.h"

namespace {
	HRESULT hr = S_OK;
	LPDIRECTINPUT8 dInput = nullptr;
	LPDIRECTINPUTDEVICE8 diKeyboardDevice = nullptr;
	LPDIRECTINPUTDEVICE8 diMouseDevice = nullptr;
	DIPROPDWORD diPDW = {};
	DIDEVICEOBJECTDATA deviceBuffer[Input::DEVICE_BUFFER_SIZE] = {};

	bool InitDirectInput() {

		hr = DirectInput8Create(GameWnd::GetHInstance(), DIRECTINPUT_VERSION, IID_IDirectInput8, (void**)&dInput, NULL);
		if (FAILED(hr)) {
			MessageBox(NULL, "InitDirectInput(): Failed to create DirectInput.", "ERROR", MB_ICONERROR);
			return false;
		}

		diPDW.diph.dwSize = sizeof(DIPROPDWORD);
		diPDW.diph.dwHeaderSize = sizeof(DIPROPHEADER);
		diPDW.diph.dwObj = 0;
		diPDW.diph.dwHow = DIPH_DEVICE;
		diPDW.dwData = Input::DEVICE_BUFFER_SIZE;

		return true;
	}

	bool InitDIKeyboardDevice() {
		hr = dInput->CreateDevice(GUID_SysKeyboard, &diKeyboardDevice, NULL);
		if (FAILED(hr)) {
			MessageBox(NULL, "InitDIKeyboardDevice(): Failed to create keyboard device.", "ERROR", MB_ICONERROR);
			return false;
		}

		diKeyboardDevice->SetDataFormat(&c_dfDIKeyboard);
		diKeyboardDevice->SetCooperativeLevel(GameWnd::GetHWnd(), DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);

		hr = diKeyboardDevice->SetProperty(DIPROP_BUFFERSIZE, &diPDW.diph);
		if (FAILED(hr)) {
			MessageBox(NULL, "InitDIKeyboardDevice(): Failed to set property of keyboard device.", "ERROR", MB_ICONERROR);
			return false;
		}

		diKeyboardDevice->Acquire();
		return true;
	}

	bool InitDIMouseDevice() {
		hr = dInput->CreateDevice(GUID_SysMouse, &diMouseDevice, NULL);
		if (FAILED(hr)) {
			MessageBox(NULL, "InitDIMouseDevice(): Failed to create mouse device.", "ERROR", MB_ICONERROR);
			return false;
		}

		diMouseDevice->SetDataFormat(&c_dfDIMouse);
		diMouseDevice->SetCooperativeLevel(GameWnd::GetHWnd(), DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);

		hr = diMouseDevice->SetProperty(DIPROP_BUFFERSIZE, &diPDW.diph);
		if (FAILED(hr)) {
			MessageBox(NULL, "InitDIMouseDevice(): Failed to set property of mouse device.", "ERROR", MB_ICONERROR);
			return false;
		}

		diMouseDevice->Acquire();
		return true;
	}
}

namespace Input {
    
	BYTE diKeys[256] = { 0 };
    DIMOUSESTATE mouseState = {};
    float mousePosX = 300;
    float mousePosY = 300;

	void Update() {
		if (diKeyboardDevice) {
			diKeyboardDevice->GetDeviceState(sizeof(diKeys), diKeys);
		}
		if (diMouseDevice) {
			diMouseDevice->GetDeviceState(sizeof(DIMOUSESTATE), &mouseState);
			mousePosX += mouseState.lX;
			mousePosY += mouseState.lY;

			mousePosX = std::max(0.0f, std::min(mousePosX, GameWnd::GetWidth() - 32.0f));
			mousePosY = std::max(0.0f, std::min(mousePosY, GameWnd::GetHeight() - 32.0f));
		}
		Game::GetCursor()->GetSprite()->SetPosition({ mousePosX , mousePosY });
		Game::GetCursor()->Update();
	}

	bool Init() {
		if (!InitDirectInput()) return false;
		if (!InitDIKeyboardDevice()) return false;
		if (!InitDIMouseDevice()) return false;
		return true;
	}

	void ShutDown() {
		if (diKeyboardDevice) {
			diKeyboardDevice->Unacquire();
			diKeyboardDevice->Release();
			diKeyboardDevice = nullptr;
		}
		if (diMouseDevice) {
			diMouseDevice->Unacquire();
			diMouseDevice->Release();
			diMouseDevice = nullptr;
		}
		if (dInput) {
			dInput->Release();
			dInput = nullptr;
		}
	}

	void AcquireDevices() {
		if (diKeyboardDevice) diKeyboardDevice->Acquire();
		if (diMouseDevice) diMouseDevice->Acquire();
	}

	void UnacquireDevices() {
		if (diKeyboardDevice) diKeyboardDevice->Unacquire();
		if (diMouseDevice) diMouseDevice->Unacquire();
	}
}