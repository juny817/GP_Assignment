#include "Game2Data.h"
#include "GameWnd.h"

GameObjectData game2GameObjectData[GAME2_OBJ_COUNT] = {
    // ground
    { "Assets/ground.png", 
       2048, 1024,
       {0,700}, 
       {1,1},
      D3DCOLOR_ARGB(255,255,255,255), 
      0, 
      true, 0, 1, 1, 1, 1, 1, 0,
      GameObjectData::Type::Environment, true, GameObjectData::RenderType::Horizontal,
      GameObjectData::SpriteType::Square, true, {0,0}, 
      false, {0, 380, 1300, 480},
      false, {0, 680, 1300, 880}
    },
    { "Assets/tower.png",
       420, 130,
       {100, 450},
       {4,4},
      D3DCOLOR_ARGB(255,255,255,255),
      0,
      true, 0, 6, 1, 6, 1, 15, 6,
      GameObjectData::Type::Environment, true, GameObjectData::RenderType::Horizontal,
      GameObjectData::SpriteType::Square,
      true, {64, 64},
      true,{0, 0, 50, 130},
      false, {0, 0, 0, 0}
    },
    { "Assets/Goblin.png",
       155, 213,
       {100, 400},
       {0.5,0.5},
      D3DCOLOR_ARGB(255,255,255,255),
      0,
      true, 0, 1, 1, 1, 1, 15, 0,
      GameObjectData::Type::Environment, true, GameObjectData::RenderType::Horizontal,
      GameObjectData::SpriteType::Square,
      true, {64, 64},
      true,{0, 0, 50, 130},
      false, {0, 0, 0, 0}
    },
    { "Assets/arrow_sheet.png",
       112, 105,
       {230,425},
       {3,2},
      D3DCOLOR_ARGB(255,255,255,255),
      0,
      true, 0, 20, 5, 4, 1, 5, 20,
      GameObjectData::Type::Interactable, true, GameObjectData::RenderType::Horizontal,
      GameObjectData::SpriteType::Square,
      false, {0, 10},
      true,{},
      true, {0, 0, 64, 64}
    },
    { "Assets/blueSlime.png",
        896, 44,
        {700,670},
        {2,2},
        D3DCOLOR_ARGB(255,255,255,255),
        0,
        true, 0, 7, 1, 7, 1, 5, 7,
        GameObjectData::Type::Enermy, true, GameObjectData::RenderType::Horizontal,
        GameObjectData::SpriteType::Square,
        true, {34,37},
        true,{},
        false, {0, 15, 65, 63}
    },
    { "Assets/woodenBoxSpriteSheet.png",
        446, 64,
        {140,400},
        {2,2},
        D3DCOLOR_ARGB(255,255,255,255),
        0,
        true, 0, 7, 1, 7, 1, 5, 1,
        GameObjectData::Type::Interactable, true, GameObjectData::RenderType::Horizontal,
        GameObjectData::SpriteType::Square,
        false, {34,37},
        true,{},
        false, {22, 23, 47, 48}
    }
};

UIComponentData game2UIData[GAME2_UI_COUNT] = {
    {   {50, 0, 500, 100},
        "[W]/[S] to adjust angle\nAngle: -270° (Direction: Right Down)",
        DT_LEFT | DT_VCENTER,
        D3DCOLOR_XRGB(255, 255, 255), -1, // chLength
        Graphics::FontType::Body, true
    },
    {   {50, 0, 500, 300},
        "[A]/[D] to adjust power\nPower: ",
        DT_LEFT | DT_VCENTER,
        D3DCOLOR_XRGB(255, 255, 255), -1, // chLength
        Graphics::FontType::Body, true
    },
    {   {50, 0, 500, 500},
        "[UP] increase mass\n[DOWN] decrease mass\nMass: ",
        DT_LEFT | DT_VCENTER,
        D3DCOLOR_XRGB(255, 255, 255), -1, // chLength
        Graphics::FontType::Body, true
    },
    {   {50, 0, 500, 650},
        "Press Enter to throw",
        DT_LEFT | DT_VCENTER,
        D3DCOLOR_XRGB(255, 255, 255), -1, // chLength
        Graphics::FontType::Body, true
    }
    ,
    {   {550, 0, 1000, 100},
        "Box Left: ",
        DT_LEFT | DT_VCENTER,
        D3DCOLOR_XRGB(255, 255, 255), -1, // chLength
        Graphics::FontType::Body, true
    },
    {   {550, 0, 1000, 300},
        "Enermy Left: ",
        DT_LEFT | DT_VCENTER,
        D3DCOLOR_XRGB(255, 255, 255), -1, // chLength
        Graphics::FontType::Body, true
    },
    {   {550, 0, 1000, 500},
        "Difficulty: ",
        DT_LEFT | DT_VCENTER,
        D3DCOLOR_XRGB(255, 255, 255), -1, // chLength
        Graphics::FontType::Body, true
    },
    {   {550, 0, 1100, 700},
        "Adjust your power to 10 to hit the slime",
        DT_LEFT | DT_VCENTER,
        D3DCOLOR_XRGB(255, 0, 0), -1, // chLength
        Graphics::FontType::Title, true
    }
    ,
    {   {1050, 0, 1300, 100},
        "Press P to pause",
        DT_LEFT | DT_VCENTER,
        D3DCOLOR_XRGB(255, 0, 0), -1, // chLength
        Graphics::FontType::Body, true
    }
};

UIComponentData panelUIData[PANEL_UI_COUNT] = {
    {   
        {0, 0, 1296, 500},
        "Pause",
        DT_CENTER | DT_VCENTER,
        D3DCOLOR_XRGB(255, 255, 255), -1, // chLength
        Graphics::FontType::Title, false
    },
    // button 1: Resume
    {   {0, 0, 200, 50},
        "Resume",
        DT_CENTER | DT_VCENTER,
        D3DCOLOR_XRGB(222, 0, 0), -1,
        Graphics::FontType::Button, false,
        200, 50, true,
        {0, 0, 200, 50}, "Assets/whiteBg.png",
        {400.0f, 354.5f}, {1.0f, 1.0f}, {100.0f, 25.0f}, 0.0f, true, 1,
        UIComponentData::ButtonEvent::None,
        true,
        {}
    },
    // button 2: Main Menu
    {   {0, 0, 200, 50},
        "Main Menu",
        DT_CENTER | DT_VCENTER,
        D3DCOLOR_XRGB(222, 0, 0), -1,
        Graphics::FontType::Button, false,
        200, 50, true,
        {0, 0, 200, 50}, "Assets/whiteBg.png",
        {700.0f, 354.5f}, {1.0f, 1.0f}, {100.0f, 25.0f}, 0.0f, true, 1,
        UIComponentData::ButtonEvent::MainMenu,
        true,
        {}
    }
};