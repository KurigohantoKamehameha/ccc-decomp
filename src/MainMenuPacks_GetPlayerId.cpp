#include "game/character_assets.h"

extern "C" int MainMenuPacks_GetPlayerId(CharacterAssets *assets)
{
    return assets->playerId;
}
