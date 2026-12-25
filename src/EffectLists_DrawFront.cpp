#include "game/effect_lists_funcs.h"
#include "game/battle_effect_globals.h"
#include "game/field_effect_globals.h"

extern "C" int EffectList_DrawFront(void *);

void EffectLists_DrawFront(int p0)
{
    if (!(p0 == 0)) {
        EffectList_DrawFront((&g_BattleEffectList));
        return;
    }
    EffectList_DrawFront((&g_FieldEffectList));
}
