#pragma once
#include <windows.h>

namespace Program {
	bool InitProgram(WNDPROC WindowProcedure); // main entry
	void ShutDownProgram(); // main exit
}