#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"

extern "C" void *g_BattleEffectLoader;

int BattleEffect_IsUnitPacksLoaded(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_IsUnitPacksLoaded((BattleEffectLoader *)g_BattleEffectLoader);
    return 0;
}
