#include "game/chara_assets_funcs.h"
#include "game/chara_assets_globals.h"

int CharaAssets_GetPartnerImage(void)
{
    if (g_CharaAssets)
        return CharaAssets_GetPartnerId((CharacterAssets *)g_CharaAssets);
    return -1;
}
