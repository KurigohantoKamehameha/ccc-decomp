#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"

extern "C" void *g_BattleEffectLoader;

void BattleEffect_RequestVs(int arg0, int arg1, int arg2, int arg3)
{
    if (g_BattleEffectLoader)
        Battle_RequestVsPack((int)g_BattleEffectLoader);
}
