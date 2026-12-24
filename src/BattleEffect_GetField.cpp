#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_loader_globals.h"

int BattleEffect_GetField(int p0)
{
    if (g_BattleEffectLoader == 0) {
        return 0;
    }
    int result = BattleEffectLoader_GetField((void *)g_BattleEffectLoader, p0, p0);
    return result;
}
