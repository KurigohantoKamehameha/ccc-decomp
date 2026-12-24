#include "game/chara_assets_funcs.h"

extern "C" void *g_CharaAssets;

int CharaAssets_Request(void)
{
    if (g_CharaAssets)
        return CharaAssets_Release((CharacterAssets *)g_CharaAssets);
    return 0;
}
