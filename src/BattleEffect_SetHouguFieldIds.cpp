#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_loader_globals.h"

void BattleEffect_SetHouguFieldIds(int p0, int p1)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_SetHouguFieldIds((int)g_BattleEffectLoader, (unsigned int *)p0, p1, p1);
}
