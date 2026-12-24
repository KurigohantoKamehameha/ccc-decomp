#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_loader_globals.h"

void BattleEffect_SetBaseFieldSlot(int p0)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_SetBaseFieldSlot((void *)g_BattleEffectLoader, p0, p0);
}
