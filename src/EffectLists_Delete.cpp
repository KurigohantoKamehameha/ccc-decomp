#include "game/effect_lists_funcs.h"

extern "C" char g_FieldEffectList[];
extern "C" char g_BattleEffectList[];
extern "C" int EffectList_Delete(void *, int);

void EffectLists_Delete(int p0)
{
    if (p0 == 0) {
        return;
    }
    EffectList_Delete((&g_FieldEffectList), p0);
    EffectList_Delete((&g_BattleEffectList), p0);
    return;
}
