#include "game/chara_assets_funcs.h"
#include "game/chara_assets_globals.h"

int CharaAssets_IsLoaded(void)
{
    if (g_CharaAssets)
        return CharaAssets_IsReady((CharacterAssets *)g_CharaAssets);
    return 0;
}
