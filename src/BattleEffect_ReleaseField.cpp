#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_loader_globals.h"

void BattleEffect_ReleaseField(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_ReleaseField(g_BattleEffectLoader);
}
