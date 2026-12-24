#include "game/chara_assets_funcs.h"
#include "game/chara_assets_globals.h"

int CharaAssets_Request(void)
{
    if (g_CharaAssets)
        return CharaAssets_Release((CharacterAssets *)g_CharaAssets);
    return 0;
}
