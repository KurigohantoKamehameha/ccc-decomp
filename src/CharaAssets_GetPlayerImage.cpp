#include "game/chara_assets_funcs.h"

extern "C" void *g_CharaAssets;

int CharaAssets_GetPlayerImage(void)
{
    if (g_CharaAssets)
        return CharaAssets_GetPlayerId((CharacterAssets *)g_CharaAssets);
    return -1;
}
