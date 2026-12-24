#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_loader_globals.h"

int BattleEffect_IsVsLoaded(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_IsVsLoaded((int)g_BattleEffectLoader);
    return 0;
}
