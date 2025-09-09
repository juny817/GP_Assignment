#include "Level1Data.h"

GameObjectData level1GameObjectData[LEVEL1_OBJ_COUNT] = {
    // player 1
    { "Assets/spaceship.png", 64, 64, {300,300}, {1,1},
      D3DCOLOR_ARGB(255,255,255,255), 1.0f, true, 0, 4, 2, 2, 1, 1, 2,
      GameObjectData::Type::Player, true, GameObjectData::RenderType::Vertical,
      GameObjectData::SpriteType::Circle, true, {}, true, {}, true, {}
    }/*,*/

    // player 2
    /*{ "Assets/spaceship.png", 64, 64, {400,400}, {1,1},
      D3DCOLOR_ARGB(255,255,255,255), 1.0f, true, 0, 4, 2, 2, 1, 1, 2,
      GameObjectData::Type::Player, true, GameObjectData::RenderType::Vertical,
      GameObjectData::SpriteType::Circle, true, {0,0} }*/
};


