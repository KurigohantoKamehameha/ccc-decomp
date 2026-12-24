#include "game/effect_list_funcs.h"
#include "game/effect_lists_funcs.h"
#include "game/effect_system_funcs.h"

extern "C" char g_FieldEffectList[];
extern "C" char g_BattleEffectList[];

int EffectLists_Contains(int p0, int arg1, int arg2, int arg3)
{
    if (!(p0 == 0)) {
        int r0 = EffectSystem_IsBattle();
        if (!(r0 == 0)) {
            int r2 = EffectList_Contains((&g_BattleEffectList), (void *)p0);
            if (!(r2 != 0)) {
                int r3 = EffectList_Contains((&g_FieldEffectList), (void *)p0);
                return r3;
            }
            return 0x1;
        }
        int r1 = EffectList_Contains((&g_FieldEffectList), (void *)p0);
        return r1;
    }
    return 0;
}
