#include "game/effect_list.h"
#include "game/effect.h"

extern "C" {
void Effect_Update(struct Effect *, float);

void EffectList_Update(EffectList *effectList, float t)
{
    int i;
    if (!((struct Effect *)effectList->effects))
        return;
    for (i = 0; i < effectList->count; i++) {
        struct Effect *e = &((struct Effect *)effectList->effects)[i];
        int ok = e ? (e->data && e->list && e->tracks) : 0;
        if (ok)
            Effect_Update(e, t);
    }
}
}
