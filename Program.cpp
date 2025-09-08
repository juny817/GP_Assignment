#include "Program.h"
#include "GameWnd.h"
#include "Game.h"
#include "Graphics.h"
#include "Input.h"

namespace Program {

	bool InitProgram(WNDPROC WindowProcedure) {
		if (!GameWnd::Init(WindowProcedure)) return false;
		if (!Graphics::Init()) return false;
		if (!Input::Init()) return false;
		if (!Game::InitGame()) return false;
		return true;
	}

	void ShutDownProgram() {
		Input::ShutDown();
		Graphics::ShutDown();
		GameWnd::ShutDown();
	}
}