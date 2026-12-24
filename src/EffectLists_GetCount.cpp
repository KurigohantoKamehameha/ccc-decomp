#include "game/effect_list_funcs.h"
#include "game/effect_lists_funcs.h"

extern "C" char g_FieldEffectList[];
extern "C" char g_BattleEffectList[];

int EffectLists_GetCount(int arg0, int arg1)
{
    int r0 = EffectList_GetCount((EffectList *)(&g_FieldEffectList));
    int r1 = EffectList_GetCount((EffectList *)(&g_BattleEffectList));
    return (r0 + r1);
}
