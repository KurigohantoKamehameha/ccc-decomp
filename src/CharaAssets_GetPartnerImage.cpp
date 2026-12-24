#include "game/chara_assets_funcs.h"

extern "C" void *g_CharaAssets;

int CharaAssets_GetPartnerImage(void)
{
    if (g_CharaAssets)
        return CharaAssets_GetPartnerId((CharacterAssets *)g_CharaAssets);
    return -1;
}
