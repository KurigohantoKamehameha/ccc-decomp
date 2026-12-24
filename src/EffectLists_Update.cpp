#include "game/effect_list_funcs.h"
#include "game/effect_lists_funcs.h"

extern "C" char g_FieldEffectList[1];
extern "C" char g_BattleEffectList[1];

void EffectLists_Update(float v)
{
    EffectList_Update((EffectList *)g_FieldEffectList, v);
    EffectList_Update((EffectList *)g_BattleEffectList, v);
}
