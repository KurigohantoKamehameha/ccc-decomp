#include "game/effect_list.h"
#include "game/effect_list_funcs.h"

int EffectList_GetCount(EffectList *effectList)
{
    if (effectList == 0) {
        return 0;
    }
    return effectList->used;
}
