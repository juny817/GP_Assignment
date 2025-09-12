#include "MainMenuData.h"
#include "GameWnd.h"

UIComponentData mainMenuUIData[MAINMENU_UI_COUNT] = {
    // Game Title
    {   {0, 0, 1296, 300}, 
        "2 in 1 Game Pack: Space Cleaner + Slime Out !",
        DT_CENTER | DT_VCENTER, 
        D3DCOLOR_XRGB(255, 255, 255), -1, // chLength
        Graphics::FontType::Title, true
    },
    // button 1: Game 1
    {   {0, 0, 250, 50},
        "Space Cleaner",
        DT_CENTER | DT_VCENTER,
        D3DCOLOR_XRGB(222, 0, 0),
        -1,
        Graphics::FontType::Button,
        true,
        200, 50,
        true,
        {0, 0, 250, 50},
        "Assets/whiteBg.png",
        {498.0f, 254.5f},
        {1.0f, 1.0f},
        {100.0f, 25.0f},
        0.0f,
        true,
        1,
        UIComponentData::ButtonEvent::Level1,
        true,
        {}
    },

    // button 2: Game 2
    {   {0, 0, 250, 50},
        "Slime Out !",
        DT_CENTER | DT_VCENTER, 
        D3DCOLOR_XRGB(222, 0, 0), -1,
        Graphics::FontType::Button, true,
        200, 50, true,
        {0, 0, 250, 50}, "Assets/whiteBg.png",
        {498.0f, 354.5f}, {1.0f, 1.0f}, {100.0f, 25.0f}, 0.0f, true, 1,
        UIComponentData::ButtonEvent::Game2,
        true,
        {}
    },

    // button 3: Quit
    {   {0, 0, 250, 50}, "Quit",
        DT_CENTER | DT_VCENTER, 
        D3DCOLOR_XRGB(222, 0, 0), -1,
        Graphics::FontType::Button, true,
        200, 50, true,
        {0, 0, 250, 50}, "Assets/whiteBg.png",
        {498.0f, 454.5f}, {1.0f, 1.0f}, {100.0f, 25.0f}, 0.0f, true, 1,
        UIComponentData::ButtonEvent::Quit,
        true,
        {}
    }
};