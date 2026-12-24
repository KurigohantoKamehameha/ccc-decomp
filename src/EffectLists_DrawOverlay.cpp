#include "game/effect_lists_funcs.h"
#include "game/battle_effect_globals.h"
#include "game/field_effect_globals.h"

extern "C" int EffectList_DrawOverlay(void *);

int EffectLists_DrawOverlay(int p0)
{
    if (!(p0 == 0)) {
        int r1 = EffectList_DrawOverlay((&g_BattleEffectList));
        return r1;
    }
    int r0 = EffectList_DrawOverlay((&g_FieldEffectList));
    return r0;
}
