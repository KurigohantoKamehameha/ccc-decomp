#include "game/chara_assets_funcs.h"

extern "C" void *g_CharaAssets;

void CharaAssets_Update(void)
{
    if (g_CharaAssets)
        CharaAssets_UpdateLoad((CharacterAssets *)g_CharaAssets);
}
