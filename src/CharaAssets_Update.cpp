#include "game/chara_assets_funcs.h"
#include "game/chara_assets_globals.h"

void CharaAssets_Update(void)
{
    if (g_CharaAssets)
        CharaAssets_UpdateLoad((CharacterAssets *)g_CharaAssets);
}
