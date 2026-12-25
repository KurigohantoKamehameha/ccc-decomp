#include "game/effect_list.h"
#include "game/effect.h"
#include "game/effect_funcs.h"

static inline int Busy(Effect *effect)
{
    if (!effect)
        return 0;
    return effect->data && effect->list && effect->tracks;
}

Effect *EffectList_New(EffectList *effectList, int data, int list, int pack, int flag)
{
    int i;
    if (effectList->used < effectList->count) {
        for (i = 0; i < effectList->count; i++) {
            if (Busy(&((Effect *)effectList->effects)[i]))
                continue;
            Effect_Init(&((Effect *)effectList->effects)[i]);
            if (Effect_Setup(&((Effect *)effectList->effects)[i], data, list, pack, flag)) {
                effectList->used++;
                return &((Effect *)effectList->effects)[i];
            }
        }
    }
    return 0;
}
