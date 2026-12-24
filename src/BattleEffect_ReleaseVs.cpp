#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"

extern "C" void *g_BattleEffectLoader;

void BattleEffect_ReleaseVs(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_ReleaseVs((BattleEffectLoader *)g_BattleEffectLoader);
}
