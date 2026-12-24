#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_globals.h"

void BattleEffect_UpdateCurrentLoad(void)
{
    if (g_BattleEffectLoader)
        BattleEffect_UpdateLoad(g_BattleEffectLoader);
}
