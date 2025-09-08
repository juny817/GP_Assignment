#include "Text.h"
#include <iostream>

Text::Text(const RECT& rect, 
            const std::string& content, 
            DWORD format, 
            D3DCOLOR color, 
            int chLength, 
            Graphics::FontType fontType
) :
    textRect(rect), 
    content(content), 
    format(format),
    color(color),
    chLength(chLength),
    fontType(fontType)
{}

// Getter
RECT& Text::GetRect() { return textRect; }
int Text::GetLength() const { return chLength; }
LPCSTR Text::GetContent() const { return content.c_str(); }
DWORD Text::GetFormat() const { return format; }
D3DCOLOR Text::GetColor() const { return color; }
Graphics::FontType Text::GetFontType() const { return fontType; }

// Setter
void Text::SetRect(const RECT& rect) { textRect = rect; }
void Text::SetContent(const std::string& newContent) { content = newContent; }
void Text::SetChLength(int l) { chLength = l; }
void Text::SetFormat(DWORD newFormat) { format = newFormat; }
void Text::SetColor(D3DCOLOR newColor) { color = newColor; }
void Text::SetFontType(Graphics::FontType t) { fontType = t; }