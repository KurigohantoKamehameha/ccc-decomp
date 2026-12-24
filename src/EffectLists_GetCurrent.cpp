#include "game/effect_lists_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/battle_effect_globals.h"
#include "game/field_effect_globals.h"

void *EffectLists_GetCurrent(void)
{
    int r0 = EffectSystem_IsBattle();
    if (!(r0 == 0)) {
        return (&g_BattleEffectList);
    }
    return (&g_FieldEffectList);
}
