#pragma once
#include <Windows.h>

namespace GameWnd {
    bool Init(WNDPROC WindowProcedure);
    void ShutDown();

    HWND GetHWnd();
    HINSTANCE GetHInstance();
    int GetWidth();
    int GetHeight();
    bool IsWindowed();
}
