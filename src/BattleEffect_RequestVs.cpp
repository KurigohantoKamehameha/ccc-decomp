#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_effect_loader_globals.h"

void BattleEffect_RequestVs(void)
{
    if (g_BattleEffectLoader)
        Battle_RequestVsPack((int)g_BattleEffectLoader);
}
