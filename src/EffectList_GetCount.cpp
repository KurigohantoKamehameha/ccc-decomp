#include "game/effect_list.h"

extern "C" int EffectList_GetCount(EffectList *p0)
{
    if (p0 == 0) {
        return 0;
    }
    return p0->used;
}
