#include "game/chara_assets_funcs.h"

extern "C" void *g_CharaAssets;

int CharaAssets_IsLoaded(void)
{
    if (g_CharaAssets)
        return CharaAssets_IsReady((CharacterAssets *)g_CharaAssets);
    return 0;
}
