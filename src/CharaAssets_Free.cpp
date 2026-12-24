#include "game/chara_assets_funcs.h"
#include "game/chara_assets_globals.h"

void CharaAssets_Free(void)
{
    if (g_CharaAssets)
        CharaAssets_FreeAll((CharacterAssets *)g_CharaAssets);
}
