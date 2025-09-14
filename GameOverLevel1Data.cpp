#include "GameOverLevel1Data.h"
#include "GameWnd.h"

UIComponentData gameOverLevel1UIData[GAMEOVERLEVEL1_UI_COUNT] = {
    // Game Over Title
    {   {0, 0, 1296, 300},
        "Game Over",
        DT_CENTER | DT_VCENTER,
        D3DCOLOR_XRGB(255, 255, 255), -1, // chLength
        Graphics::FontType::Title, true
    },
    // Subtitle
    {   {0, 0, 1296, 500},
        "Thank you for your playing !",
        DT_CENTER | DT_VCENTER,
        D3DCOLOR_XRGB(255, 255, 255), -1, // chLength
        Graphics::FontType::Body, true
    },
    // button 1: Replay
    {   {0, 0, 200, 50},
        "Replay ?",
        DT_CENTER | DT_VCENTER,
        D3DCOLOR_XRGB(222, 0, 0), -1,
        Graphics::FontType::Button, true,
        200, 50, true,
        {0, 0, 200, 50}, "Assets/whiteBg.png",
        {350.0f, 354.5f}, {1.0f, 1.0f}, {100.0f, 25.0f}, 0.0f, true, 1,
        UIComponentData::ButtonEvent::Level1,
        true,
        {}
    },
    // button 2: Main Menu
    {   {0, 0, 200, 50},
        "Main Menu",
        DT_CENTER | DT_VCENTER,
        D3DCOLOR_XRGB(222, 0, 0), -1,
        Graphics::FontType::Button, true,
        200, 50, true,
        {0, 0, 200, 50}, "Assets/whiteBg.png",
        {750.0f, 354.5f}, {1.0f, 1.0f}, {100.0f, 25.0f}, 0.0f, true, 1,
        UIComponentData::ButtonEvent::MainMenu,
        true,
        {}
    }
};