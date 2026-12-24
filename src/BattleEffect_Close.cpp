#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_globals.h"

void BattleEffect_Close(void)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffect_Dtor((BattleEffects *)g_BattleEffectLoader, 3);
    g_BattleEffectLoader = 0;
}
