#pragma once
#include <d3dx9.h>
#include <string>
#include "Graphics.h"

class Text
{
public:
    Text(const RECT& rect, 
        const std::string& content, 
        DWORD format, 
        D3DCOLOR color,
        int chLength,
        Graphics::FontType fontType
    );

    // Getter
    RECT& GetRect();
    int GetLength() const;
    LPCSTR GetContent() const;
    DWORD GetFormat() const;
    D3DCOLOR GetColor() const;
    Graphics::FontType GetFontType() const;

    // Setter
    void SetRect(const RECT& rect);
    void SetContent(const std::string& content);
    void SetFormat(DWORD format);
    void SetColor(D3DCOLOR color);
    void SetChLength(int l);
    void SetFontType(Graphics::FontType t);
private:
	RECT textRect = {};
    int chLength = {};
    std::string content = {};
    DWORD format = {};
    D3DCOLOR color = {};
    Graphics::FontType fontType;
};

