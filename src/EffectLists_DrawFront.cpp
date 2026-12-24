#include "game/effect_lists_funcs.h"

extern "C" char g_FieldEffectList[];
extern "C" char g_BattleEffectList[];
extern "C" int EffectList_DrawFront(void *);

int EffectLists_DrawFront(int p0)
{
    if (!(p0 == 0)) {
        int r1 = EffectList_DrawFront((&g_BattleEffectList));
        return r1;
    }
    int r0 = EffectList_DrawFront((&g_FieldEffectList));
    return r0;
}
