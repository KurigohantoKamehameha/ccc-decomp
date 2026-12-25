#include "game/effect_lists_funcs.h"
#include "game/battle_effect_globals.h"
#include "game/field_effect_globals.h"

extern "C" int EffectList_Create(void *, int);

void EffectLists_Create(int p0)
{
    if (!(p0 == 0)) {
        EffectList_Create((&g_BattleEffectList), 0x40);
        return;
    }
    EffectList_Create((&g_FieldEffectList), 0x40);
}
