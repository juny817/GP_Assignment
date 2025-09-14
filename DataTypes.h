#pragma once
#include <string>
#include <d3dx9.h>
#include "Graphics.h"

// --------------------
// GameObject Data
// --------------------
struct GameObjectData {
    enum class Type { Player, Environment, Interactable, Enermy, Meteor };
    enum class RenderType { Horizontal, Vertical };
    enum class SpriteType { Square, Circle };

    std::string texturePath;
    int textureWidth;
    int textureHeight;
    D3DXVECTOR2 position;
    D3DXVECTOR2 scale;
    D3DCOLOR color;
    float rotation;
    bool isVisible;
    int currentFrame;
    int ttlFrames;
    int ttlRow;
    int ttlCol;
    int zOrder;
    int framesPerStep;
    int usedFrames;
    Type type;
    bool active;
    RenderType renderType;
    SpriteType spriteType;
    bool calcCenter;
    D3DXVECTOR2 center;
    bool calcRenderRect;
    RECT renderRect;
    bool calcCollisionRect;
    RECT collisionRect;

    GameObjectData(
        const std::string& texPath,
        int texW, int texH,
        D3DXVECTOR2 pos,
        D3DXVECTOR2 scl,
        D3DCOLOR col,
        float rot,
        bool visible,
        int currFrame,
        int totalFrames,
        int totalRow,
        int totalCol,
        int z,
        int fps,
        int usedF,
        Type t,
        bool active,
        RenderType renderType,
        SpriteType spriteType,
        bool calcCenter,
        D3DXVECTOR2 center,
        bool calcRenderRect = true,
        RECT renderRect = {0, 0, 0, 0},
        bool calcCollisionRect = true,
        RECT collisionRect = {0, 0, 0, 0}
    ) :
        texturePath(texPath),
        textureWidth(texW),
        textureHeight(texH),
        position(pos),
        scale(scl),
        color(col),
        rotation(rot),
        isVisible(visible),
        currentFrame(currFrame),
        ttlFrames(totalFrames),
        ttlRow(totalRow),
        ttlCol(totalCol),
        zOrder(z),
        framesPerStep(fps),
        usedFrames(usedF),
        type(t),
        active(active),
        renderType(renderType),
        spriteType(spriteType),
        calcCenter(calcCenter),
        center(center),
        calcRenderRect(calcRenderRect),
        renderRect(renderRect),
        calcCollisionRect(calcCollisionRect),
        collisionRect(collisionRect)
    {}
};

struct UIComponentData {

    enum class ButtonEvent {
        None,
        MainMenu,
        Level1,
        Game2,
        Quit
    };

    // Text attributes
    RECT textRect;
    std::string content;
    DWORD format;
    D3DCOLOR color;
    int chLength;
    Graphics::FontType fontType;

    // Optional button sprite attributes
    RECT spriteRect;
    std::string spriteTexturePath;
    int textureWidth;
    int textureHeight;
    D3DXVECTOR2 position;
    D3DXVECTOR2 scale;
    bool calcCenter;
    D3DXVECTOR2 center;
    float rotation;
    bool isVisible;
    int zOrder;
    ButtonEvent buttonEvent;
    bool calcCollisionRect;
    RECT collisionRect;

    bool active;

    // Constructor
    UIComponentData(
        RECT textRect_,
        const std::string& content_,
        DWORD format_,
        D3DCOLOR color_,
        int chLength_,
        Graphics::FontType fontType_,
        bool active_,
        int texW = 0, int texH = 0,
        bool calcCenter_ = true,
        RECT spriteRect_ = { 0, 0, 0, 0 },
        const std::string& spriteTexturePath_ = "",
        D3DXVECTOR2 position_ = { 0.0f, 0.0f },
        D3DXVECTOR2 scale_ = { 1.0f, 1.0f },
        D3DXVECTOR2 center_ = { 0.0f, 0.0f },
        float rotation_ = 0.0f,
        bool isVisible_ = true,
        int zOrder_ = 0,
        ButtonEvent buttonEvent = ButtonEvent::None,
        bool calcCollisionRect = true,
        RECT collisionRect = {0, 0, 0, 0}
    ) :
        textRect(textRect_),
        content(content_),
        format(format_),
        color(color_),
        chLength(chLength_),
        fontType(fontType_),
        active(active_),
        textureWidth(texW),
        textureHeight(texH),
        calcCenter(calcCenter_),
        spriteRect(spriteRect_),
        spriteTexturePath(spriteTexturePath_),
        position(position_),
        scale(scale_),
        center(center_),
        rotation(rotation_),
        isVisible(isVisible_),
        zOrder(zOrder_),
        buttonEvent(buttonEvent),
        calcCollisionRect(calcCollisionRect),
        collisionRect(collisionRect)
    {}
};



