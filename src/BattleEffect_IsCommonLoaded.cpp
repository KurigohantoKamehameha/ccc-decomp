#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_loader_globals.h"

int BattleEffect_IsCommonLoaded(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_IsCommonLoaded(g_BattleEffectLoader);
    return 0;
}
