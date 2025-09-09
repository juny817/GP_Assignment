#include "Game2Data.h"

GameObjectData game2GameObjectData[GAME2_OBJ_COUNT] = {
    // ground
    { "Assets/ground.png", 
       2048, 1024,
       {0,700}, 
       {1,1},
      D3DCOLOR_ARGB(255,255,255,255), 
      0, 
      true, 0, 1, 1, 1, 1, 1, 1,
      GameObjectData::Type::Environment, true, GameObjectData::RenderType::Horizontal,
      GameObjectData::SpriteType::Square, true, {0,0}, 
      false, {0, 380, 1300, 480},
      false, {0, 0, 1300, 480}
    },
    // box
    { "Assets/woodenBoxSpriteSheet.png",
       446, 64,
       {0,300},
       {2,2},
      D3DCOLOR_ARGB(255,255,255,255),
      0,
      true, 0, 7, 1, 7, 1, 15, 1,
      GameObjectData::Type::Interactable, true, GameObjectData::RenderType::Horizontal,
      GameObjectData::SpriteType::Square, 
      true, {0,0},
      true,{},
      false, {0, 0, 64, 64}
    }
};


