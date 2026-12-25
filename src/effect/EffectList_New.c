#include "game/effect_list.h"
#include "game/effect.h"
void Effect_Init(Effect *);
int Effect_Setup(Effect *, int, int, int, int);

static inline int Busy(Effect *effect)
{
    if (!effect)
        return 0;
    return effect->data && effect->list && effect->tracks;
}

Effect *EffectList_New(EffectList *effectList, int a, int b, int c, int d)
{
    int i;
    if (effectList->used < effectList->count) {
        for (i = 0; i < effectList->count; i++) {
            if (Busy(&((Effect *)effectList->effects)[i]))
                continue;
            Effect_Init(&((Effect *)effectList->effects)[i]);
            if (Effect_Setup(&((Effect *)effectList->effects)[i], a, b, c, d)) {
                effectList->used++;
                return &((Effect *)effectList->effects)[i];
            }
        }
    }
    return 0;
}
