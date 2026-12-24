#include "game/effect_lists_funcs.h"
#include "game/effect_system_funcs.h"

extern "C" char g_FieldEffectList[];
extern "C" char g_BattleEffectList[];

void *EffectLists_GetCurrent(void)
{
    int r0 = EffectSystem_IsBattle();
    if (!(r0 == 0)) {
        return (&g_BattleEffectList);
    }
    return (&g_FieldEffectList);
}
