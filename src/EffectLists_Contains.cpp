#include "game/effect_list_funcs.h"
#include "game/effect_lists_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/battle_effect_globals.h"
#include "game/field_effect_globals.h"

int EffectLists_Contains(int effect)
{
    if (!(effect == 0)) {
        int r0 = EffectSystem_IsBattle();
        if (!(r0 == 0)) {
            int r2 = EffectList_Contains((&g_BattleEffectList), (void *)effect);
            if (!(r2 != 0)) {
                int r3 = EffectList_Contains((&g_FieldEffectList), (void *)effect);
                return r3;
            }
            return 0x1;
        }
        int r1 = EffectList_Contains((&g_FieldEffectList), (void *)effect);
        return r1;
    }
    return 0;
}
