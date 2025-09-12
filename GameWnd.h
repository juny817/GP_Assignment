#pragma once
#include <Windows.h>
#include <string>

namespace GameWnd {
    bool Init(WNDPROC WindowProcedure);
    void ShutDown();

    HWND GetHWnd();
    HINSTANCE GetHInstance();
    int GetWidth();
    int GetHeight();
    bool IsWindowed();
    void ModifyWindowText(const std::string& newTitle);
    void GameOverWindowText();
}
