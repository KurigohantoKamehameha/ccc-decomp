#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_loader_globals.h"

void BattleEffect_RequestField(int map)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_RequestField((void *)g_BattleEffectLoader, map, map);
}
