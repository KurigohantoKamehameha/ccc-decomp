#include "game/battle_effect_funcs.h"

extern "C" void *g_BattleEffectLoader;
extern "C" void BattleEffectLoader_StartLoad(void *);

void BattleEffect_StartLoad(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_StartLoad(g_BattleEffectLoader);
}
