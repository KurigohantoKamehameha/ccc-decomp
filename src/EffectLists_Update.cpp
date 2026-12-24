#include "game/effect_list_funcs.h"
#include "game/effect_lists_funcs.h"
#include "game/battle_effect_globals.h"
#include "game/field_effect_globals.h"

void EffectLists_Update(float v)
{
    EffectList_Update((EffectList *)g_FieldEffectList, v);
    EffectList_Update((EffectList *)g_BattleEffectList, v);
}
