#include "game/battle_effect_paths_funcs.h"
#include "game/battle_funcs.h"
#include "game/pak_funcs.h"

extern "C" char s_pack_0000_btl_vs[];

void Battle_RequestVsPack(int p0)
{
    BattleEffectPaths_SetVs((BattleEffectPaths *)(p0 + 140), (const char *)(&s_pack_0000_btl_vs));
    int r1 = (int)BattleEffectPaths_GetVsPath((BattleEffectPaths *)(p0 + 140));
    Pak_Request((const char *)r1, 0, -1, 0, 0);
}
