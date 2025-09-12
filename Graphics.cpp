#include "Graphics.h"
#include <iostream>
#include "GameWnd.h"

namespace {
    IDirect3D9* direct3D9 = nullptr;
    IDirect3DDevice9* d3dDevice = nullptr;
    D3DDISPLAYMODE d3dDM;
    D3DPRESENT_PARAMETERS d3dPP;
    LPD3DXSPRITE spriteBrush = nullptr;
    LPD3DXLINE lineBrush = nullptr;
    LPD3DXFONT titleFontBrush = nullptr;
    LPD3DXFONT bodyFontBrush = nullptr;
    LPD3DXFONT buttonFontBrush = nullptr;

    bool InitDirect3D() {
        direct3D9 = Direct3DCreate9(D3D_SDK_VERSION);
        if (!direct3D9) {
            MessageBox(NULL, "InitDirect3D(): Failed to create Direct3D9.", "ERROR", MB_ICONERROR);
            return false;
        }

        ZeroMemory(&d3dDM, sizeof(d3dDM));
        if (FAILED(direct3D9->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &d3dDM))) {
            MessageBox(NULL, "InitDirect3D(): Failed to get display mode.", "ERROR", MB_ICONERROR);
            return false;
        }

        ZeroMemory(&d3dPP, sizeof(d3dPP));
        d3dPP.Windowed = GameWnd::IsWindowed();
        d3dPP.SwapEffect = D3DSWAPEFFECT_DISCARD;
        d3dPP.BackBufferFormat = GameWnd::IsWindowed() ? d3dDM.Format : D3DFMT_X8R8G8B8;
        if (GameWnd::IsWindowed()) {
            d3dPP.BackBufferWidth = GameWnd::GetWidth();
            d3dPP.BackBufferHeight = GameWnd::GetHeight();
        }
        else {
            d3dPP.BackBufferWidth = d3dDM.Width;
            d3dPP.BackBufferHeight = d3dDM.Height;
        }
        /*d3dPP.BackBufferWidth = GameWnd::GetWidth();
        d3dPP.BackBufferHeight = GameWnd::GetHeight();*/
        d3dPP.BackBufferCount = 1;
        d3dPP.hDeviceWindow = GameWnd::GetHWnd();

        if (FAILED(direct3D9->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, GameWnd::GetHWnd(),
            D3DCREATE_SOFTWARE_VERTEXPROCESSING, &d3dPP, &d3dDevice))) {
            MessageBox(NULL, "InitDirect3D(): Failed to create D3D device.", "ERROR", MB_ICONERROR);
            return false;
        }

        std::cout << "[Direct3D Created]" << std::endl;
        return true;
    }

    bool InitSpriteBrush() {
        if (FAILED(D3DXCreateSprite(d3dDevice, &spriteBrush))) {
            MessageBox(NULL, "InitSpriteBrush(): Failed to create sprite brush.", "ERROR", MB_ICONERROR);
            return false;
        }
        return true;
    }

    bool InitLineBrush() {
        if (FAILED(D3DXCreateLine(d3dDevice, &lineBrush))) {
            MessageBox(NULL, "InitLineBrush(): Failed to create line brush.", "ERROR", MB_ICONERROR);
            return false;
        }
        return true;
    }

    bool InitFontBrush() {
        if (FAILED(D3DXCreateFont(d3dDevice, 32, 0, FW_BOLD, 1, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
            "Arial", &titleFontBrush))) {
            MessageBox(NULL, "InitFontBrush(): Failed to create title font brush.", "ERROR", MB_ICONERROR);
            return false;
        }

        if (FAILED(D3DXCreateFont(d3dDevice, 28, 0, FW_NORMAL, 1, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
            "Tahoma", &bodyFontBrush))) {
            MessageBox(NULL, "InitFontBrush(): Failed to create body font brush.", "ERROR", MB_ICONERROR);
            return false;
        }

        if (FAILED(D3DXCreateFont(d3dDevice, 32, 0, FW_SEMIBOLD, 1, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
            "Verdana", &buttonFontBrush))) {
            MessageBox(NULL, "InitFontBrush(): Failed to create button font brush.", "ERROR", MB_ICONERROR);
            return false;
        }

        return true;
    }
}

namespace Graphics {
    HRESULT hr = S_OK;

    bool Init() {
        if (!InitDirect3D()) return false;
        if (!InitSpriteBrush()) return false;
        if (!InitFontBrush()) return false;
        if (!InitLineBrush()) return false;
        return true;
    }

    void ShutDown() {
        if (lineBrush) { lineBrush->Release(); lineBrush = nullptr; }
        if (titleFontBrush) { titleFontBrush->Release(); titleFontBrush = nullptr; }
        if (bodyFontBrush) { bodyFontBrush->Release(); bodyFontBrush = nullptr; }
        if (buttonFontBrush) { buttonFontBrush->Release(); buttonFontBrush = nullptr; }
        if (spriteBrush) { spriteBrush->Release(); spriteBrush = nullptr; }
        if (d3dDevice) { d3dDevice->Release(); d3dDevice = nullptr; }
        if (direct3D9) { direct3D9->Release(); direct3D9 = nullptr; }
    }

    // Getter
    IDirect3DDevice9* GetDevice() { return d3dDevice; }
    LPD3DXSPRITE GetSpriteBrush() { return spriteBrush; }
    LPD3DXLINE GetLineBrush() { return lineBrush; }
    LPD3DXFONT GetTitleFontBrush() { return titleFontBrush; }
    LPD3DXFONT GetBodyFontBrush() { return bodyFontBrush; }
    LPD3DXFONT GetButtonFontBrush() { return buttonFontBrush; }

    LPD3DXFONT GetFontBrush(FontType type) {
        switch (type) {
        case FontType::Title:  return titleFontBrush;
        case FontType::Body:   return bodyFontBrush;
        case FontType::Button: return buttonFontBrush;
        default:               return nullptr;
        }
    }

}
