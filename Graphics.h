#pragma once
#include <d3dx9.h>

namespace Graphics {
    enum class FontType {
        Title,
        Body,
        Button
    };

    extern HRESULT hr;

    inline const D3DXMATRIX& GetIdentityMatrix() {
        static const D3DXMATRIX identity = {
            1,0,0,0,
            0,1,0,0,
            0,0,1,0,
            0,0,0,1
        };
        return identity;
    }

    bool Init();
    void ShutDown();

    IDirect3DDevice9* GetDevice();
    LPD3DXSPRITE GetSpriteBrush();
    LPD3DXLINE GetLineBrush();
    LPD3DXFONT GetTitleFontBrush();
    LPD3DXFONT GetBodyFontBrush();
    LPD3DXFONT GetButtonFontBrush();
    LPD3DXFONT GetFontBrush(FontType type);
}
