#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_loader_globals.h"

int BattleEffect_GetBaseFieldSlot(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_GetBaseFieldSlot(g_BattleEffectLoader);
    return -1;
}
