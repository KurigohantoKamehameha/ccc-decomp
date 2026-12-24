#include "game/battle_effect_funcs.h"

extern "C" void *g_BattleEffectLoader;

void BattleEffect_UpdateCurrentLoad(void)
{
    if (g_BattleEffectLoader)
        BattleEffect_UpdateLoad(g_BattleEffectLoader);
}
