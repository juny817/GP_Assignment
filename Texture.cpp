#include "Texture.h"
#include "Graphics.h"
#include <iostream>

Texture::Texture(
	const std::string& filename,
	int textureWidth,
	int textureHeight
) :
	filename(filename),
	transparent(false),
	textureWidth(textureWidth),
	textureHeight(textureHeight)
	{}

Texture::Texture(const char* filename, int textureWidth, int textureHeight) : 
filename(filename),
transparent(false),
textureWidth(textureWidth),
textureHeight(textureHeight) {};

Texture::Texture(
	const std::string& filename, 
	D3DCOLOR colorKey,
	int textureWidth,
	int textureHeight
) :
    filename(filename),
    colorKey(colorKey),
    transparent(true),
	textureWidth(textureWidth),
	textureHeight(textureHeight)
	{}

Texture::Texture(
	const char* filename,
	D3DCOLOR colorKey,
	int textureWidth,
	int textureHeight
) :
	filename(filename),
	colorKey(colorKey),
	transparent(true),
	textureWidth(textureWidth),
	textureHeight(textureHeight)
{}

Texture::~Texture() {
	if (d3dTexture)
	{
		d3dTexture->Release();
		d3dTexture = nullptr;
	}
}

bool Texture::Load() {
	if (!Graphics::GetDevice())
	{
		std::cout << "Texture::Load(): D3D Device Not Found! (" << filename << ")" << std::endl;
		return false;
	}
	
	D3DCOLOR key = transparent ? colorKey : 0;

	Graphics::hr = D3DXCreateTextureFromFileEx(
		Graphics::GetDevice(),
		filename.c_str(),
		D3DX_DEFAULT,
		D3DX_DEFAULT,
		D3DX_DEFAULT,
		0,
		D3DFMT_A8R8G8B8,
		D3DPOOL_MANAGED,
		D3DX_DEFAULT,
		D3DX_DEFAULT,
		key,
		&info,
		nullptr,
		&d3dTexture
	);

	if (FAILED(Graphics::hr)) {
		std::cout << "Texture::Load(): Failed to load texture: " << filename << std::endl;
		return false;
	}

	d3dTexture->GetLevelDesc(0, &texDesc);

	std::cout << "Texture::Load() - " << filename << " texture loaded" << std::endl;
	return true;

}

// Getters
LPDIRECT3DTEXTURE9 Texture::GetD3DTexture() const { return d3dTexture; }
const std::string& Texture::GetFilename() const { return filename; }
D3DCOLOR Texture::GetColorKey() const { return colorKey; }
bool Texture::GetTransparent() const { return transparent; }
const D3DXIMAGE_INFO& Texture::GetInfoRef() const { return info; }
const D3DSURFACE_DESC& Texture::GetTextureDescRef() const { return texDesc; }

// Texture Width
int Texture::GetTextureWidth() const { return textureWidth; }
void Texture::SetTextureWidth(int w) { textureWidth = w; }

// Texture Height
int Texture::GetTextureHeight() const { return textureHeight; }
void Texture::SetTextureHeight(int h) { textureHeight = h; }