#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_loader_globals.h"

int BattleEffect_IsUnitPacksLoaded(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_IsUnitPacksLoaded((BattleEffectLoader *)g_BattleEffectLoader);
    return 0;
}
