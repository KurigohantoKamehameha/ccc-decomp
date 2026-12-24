#include "game/character_assets.h"

extern "C" int MainMenuPacks_IsReady(CharacterAssets *assets)
{
    return ((unsigned int)(assets->state ^ 4) < 1);
}
