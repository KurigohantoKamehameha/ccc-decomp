#include "game/chara_assets_funcs.h"

extern "C" void *g_CharaAssets;

void CharaAssets_Free(void)
{
    if (g_CharaAssets)
        CharaAssets_FreeAll((CharacterAssets *)g_CharaAssets);
}
