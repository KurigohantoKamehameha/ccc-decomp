#include "game/chara_assets_funcs.h"
#include "game/chara_assets_globals.h"

void CharaAssets_Delete(void)
{
    if (g_CharaAssets == 0) {
        return;
    }
    CharaAssets_Dtor((void *)g_CharaAssets, 3);
    g_CharaAssets = 0;
}
