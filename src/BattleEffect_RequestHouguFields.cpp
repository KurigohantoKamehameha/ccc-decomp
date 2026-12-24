#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"

extern "C" void *g_BattleEffectLoader;

void BattleEffect_RequestHouguFields(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_RequestHouguFields(g_BattleEffectLoader);
}
