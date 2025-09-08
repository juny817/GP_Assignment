#include "GameWnd.h"
#include <iostream>

namespace {
    HWND g_hWnd = NULL;
    HINSTANCE g_hInstance = GetModuleHandle(NULL);
    HWND hConsole = NULL;
    WNDCLASS wndClass{};
    RECT wndRect = { 0, 0, 1280, 720 };
    int wndWidth = 0;
    int wndHeight = 0;
    bool isWindowed = true;

    const int DEFAULT_WND_POS_X = 100;
    const int DEFAULT_WND_POS_Y = 50;

    bool InitConsoleWindow() {
        if (!AllocConsole()) {
            MessageBox(NULL, "InitConsoleWindow(): Failed to allocate console window.", "ERROR", MB_ICONERROR);
            return false;
        }

        FILE* pStream;
        if (freopen_s(&pStream, "CONOUT$", "w", stdout) != 0 || !pStream) {
            MessageBox(NULL, "InitConsoleWindow(): Failed to redirect stdout.", "ERROR", MB_ICONERROR);
            return false;
        }
        if (freopen_s(&pStream, "CONOUT$", "w", stderr) != 0 || !pStream) {
            MessageBox(NULL, "InitConsoleWindow(): Failed to redirect stderr.", "ERROR", MB_ICONERROR);
            return false;
        }

        SetConsoleTitle("Debug Console");

        hConsole = GetConsoleWindow();

        if (hConsole) {
            MoveWindow(hConsole, 1120, 0, 400, 600, TRUE);
        }

        std::cout << "[Debug Console Ready]" << std::endl;

        return true;
    }

    bool InitConfig() {
        bool isAdjust = AdjustWindowRectEx(&wndRect, WS_OVERLAPPEDWINDOW, false, 0);
        wndWidth = wndRect.right - wndRect.left;
        wndHeight = wndRect.bottom - wndRect.top;
        return isAdjust;
    }

    bool InitProgramWindow(WNDPROC WindowProcedure) {
        ZeroMemory(&wndClass, sizeof(wndClass));
        wndClass.hbrBackground = (HBRUSH)GetStockObject(NULL_BRUSH);
        wndClass.hCursor = LoadCursor(NULL, IDC_ARROW);
        wndClass.hInstance = g_hInstance;
        wndClass.lpfnWndProc = WindowProcedure;
        wndClass.lpszClassName = "Game";
        wndClass.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
        wndClass.hIcon = LoadIcon(NULL, IDI_WINLOGO);

        if (!RegisterClass(&wndClass)) return false;

        int screenWidth = GetSystemMetrics(SM_CXSCREEN);
        int screenHeight = GetSystemMetrics(SM_CYSCREEN);

        if (isWindowed)
        {
            g_hWnd = CreateWindowEx(
                0, wndClass.lpszClassName, "SpaceWar!",
                WS_OVERLAPPEDWINDOW,
                DEFAULT_WND_POS_X, DEFAULT_WND_POS_Y,
                wndWidth, wndHeight,
                NULL, NULL, g_hInstance, NULL);
        }
        else 
        {
            g_hWnd = CreateWindowEx(
                0,
                wndClass.lpszClassName,
                "SpaceWar!",
                WS_POPUP,
                0, 0,
                screenWidth,
                screenHeight,
                NULL, NULL, g_hInstance, NULL
            );
        }

        if (!g_hWnd) return false;

        ShowWindow(g_hWnd, 1);
        ShowCursor(false);

        std::cout << "[Program Window Created]" << std::endl;
        return true;
    }
}

namespace GameWnd {

    bool Init(WNDPROC WindowProcedure) {
        if (!InitConfig()) return false;
        if (!InitProgramWindow(WindowProcedure)) return false;
        return true;
    }

    void ShutDown() {

        if (hConsole) FreeConsole();

        if (g_hWnd) {
            DestroyWindow(g_hWnd);
            g_hWnd = nullptr;
        }

        UnregisterClass(wndClass.lpszClassName, g_hInstance);
    }
    

    // Getter
    HWND GetHWnd() { return g_hWnd; }
    HINSTANCE GetHInstance() { return g_hInstance; }
    int GetWidth() { return wndWidth; }
    int GetHeight() { return wndHeight; }
    bool IsWindowed() { return isWindowed; }
}
