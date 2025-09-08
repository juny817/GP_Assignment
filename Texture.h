#pragma once
#include <d3dx9.h>
#include <string>

class Texture {
public:
    // not ignore color
    Texture(const std::string& filename, int textureWidth, int textureHeight);
    Texture(const char* filename, int textureWidth, int textureHeight);

    
    // ignore color
    Texture(const std::string& filename, D3DCOLOR colorKey, int textureWidth, int textureHeight);
    Texture(const char* filename, D3DCOLOR colorKey, int textureWidth, int textureHeight);
    
    bool Load();
    ~Texture();

    // Getters
    LPDIRECT3DTEXTURE9 GetD3DTexture() const;
    const std::string& GetFilename() const;
    D3DCOLOR GetColorKey() const;
    bool GetTransparent() const;
    const D3DXIMAGE_INFO& GetInfoRef() const;
    const D3DSURFACE_DESC& GetTextureDescRef() const;

    int GetTextureWidth() const;
    void SetTextureWidth(int w);

    int GetTextureHeight() const;
    void SetTextureHeight(int h);
private:
    LPDIRECT3DTEXTURE9 d3dTexture = {};
    std::string filename = {};
    D3DCOLOR colorKey = {}; // ignore color
    bool transparent = {};
    D3DXIMAGE_INFO info = {};
    D3DSURFACE_DESC texDesc = {};
    int textureWidth = {};
    int textureHeight = {};
};