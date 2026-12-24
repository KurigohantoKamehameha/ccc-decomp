#include "game/chara_assets_funcs.h"
#include "game/chara_assets_globals.h"

int CharaAssets_GetPlayerImage(void)
{
    if (g_CharaAssets)
        return CharaAssets_GetPlayerId((CharacterAssets *)g_CharaAssets);
    return -1;
}
