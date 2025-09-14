#include "Level1Data.h"

GameObjectData level1GameObjectData[LEVEL1_OBJ_COUNT] = {
    // player 1
    { "Assets/spaceship.png", 64, 64, {300,300}, {1,1},
      D3DCOLOR_ARGB(255,255,255,255), 1.0f, true, 0, 4, 2, 2, 1, 1, 2,
      GameObjectData::Type::Player, true, GameObjectData::RenderType::Vertical,
      GameObjectData::SpriteType::Circle, true, {}, true, {}, true, {}
    },
    //Rocks
    {
        "Assets/The_Rock.png",1024,128,{50,0}, {/*Todo: put random*/1,1}
        ,D3DCOLOR_ARGB(255,255,255,255),1.0f,true,0,0,1,8,1,1,1,GameObjectData::Type::Meteor,
        false,GameObjectData::RenderType::Horizontal
        ,GameObjectData::SpriteType::Circle,true,{},true,{},false,{24,24,105,100}
    },
    {
        "Assets/The_Rock.png",1024,128,{70,0}, {1,1}
        ,D3DCOLOR_ARGB(255,255,255,255),1.0f,true,0,0,1,8,1,1,1,GameObjectData::Type::Meteor,
        false,GameObjectData::RenderType::Horizontal
        ,GameObjectData::SpriteType::Circle,true,{},true,{},false,{24,24,105,100}
    },
    {
        "Assets/The_Rock.png",1024,128,{80,0}, {1,1}
        ,D3DCOLOR_ARGB(255,255,255,255),1.0f,true,0,0,1,8,1,1,1,GameObjectData::Type::Meteor,
        false,GameObjectData::RenderType::Horizontal
        ,GameObjectData::SpriteType::Circle,true,{},true,{},false,{24,24,105,100}
    },
    {
        "Assets/The_Rock.png",1024,128,{100,0}, {1,1}
        ,D3DCOLOR_ARGB(255,255,255,255),1.0f,true,0,0,1,8,1,1,1,GameObjectData::Type::Meteor,
        false,GameObjectData::RenderType::Horizontal
        ,GameObjectData::SpriteType::Circle,true,{},true,{},false,{24,24,105,100}
    },
    {
        "Assets/The_Rock.png",1024,128,{120,0}, {1,1}
        ,D3DCOLOR_ARGB(255,255,255,255),1.0f,true,0,0,1,8,1,1,1,GameObjectData::Type::Meteor,
        false,GameObjectData::RenderType::Horizontal
        ,GameObjectData::SpriteType::Circle,true,{},true,{},false,{24,24,105,100}
    }

};

UIComponentData level1UIData[LEVEL1_UI_COUNT] = {
    //HP
    {
        {50,0,500,200},"HP: ",
        DT_LEFT | DT_VCENTER,D3DCOLOR_XRGB(255, 255, 255),-1,Graphics::FontType::Body,true
     
    },
    //Time
    {
        { 50,0,500,300 },"Time: ",
         DT_LEFT | DT_VCENTER,D3DCOLOR_XRGB(255, 255, 255),-1,Graphics::FontType::Body,true
    }

};

UIComponentData panelLv1UIData[PANELLV1_UI_COUNT] = {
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
        DT_LEFT | DT_VCENTER,
        D3DCOLOR_XRGB(222, 0, 0), -1,
        Graphics::FontType::Button, false,
        200, 50, true,
        {0, 0, 200, 50}, "Assets/ButtonBG.jpg",
        {10.0f, 354.5f}, {1.0f, 1.0f}, {100.0f, 25.0f}, 0.0f, true, 1,
        UIComponentData::ButtonEvent::None,
        true,
        {}
    },
    // button 2: Main Menu
    {   {0, 0, 200, 50},
        "Main Menu",
        DT_LEFT | DT_VCENTER,
        D3DCOLOR_XRGB(222, 0, 0), -1,
        Graphics::FontType::Button, false,
        200, 50, true,
        {0, 0, 200, 50}, "Assets/ButtonBG.jpg",
        {10.0f, 444.5f}, {1.0f, 1.0f}, {100.0f, 25.0f}, 0.0f, true, 1,
        UIComponentData::ButtonEvent::MainMenu,
        true,
        {}
    }

};

