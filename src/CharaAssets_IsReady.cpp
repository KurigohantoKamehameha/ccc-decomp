#include "game/character_assets.h"
#include "game/chara_assets_funcs.h"

int CharaAssets_IsReady(CharacterAssets *assets)
{
    return ((unsigned int)(assets->state ^ 4) < 1);
}
