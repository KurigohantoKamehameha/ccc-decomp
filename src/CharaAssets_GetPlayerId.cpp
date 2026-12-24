#include "game/character_assets.h"

extern "C" int CharaAssets_GetPlayerId(CharacterAssets *assets)
{
    return assets->playerId;
}
