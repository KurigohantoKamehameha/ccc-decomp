#include "game/effect_list.h"
#include "game/effect.h"

extern "C" {
void Effect_Update(struct Effect *, float);

void EffectList_Update(struct EffectList *o, float t)
{
    int i;
    if (!((struct Effect *)o->effects))
        return;
    for (i = 0; i < o->count; i++) {
        struct Effect *e = &((struct Effect *)o->effects)[i];
        int ok = e ? (e->data && e->list && e->tracks) : 0;
        if (ok)
            Effect_Update(e, t);
    }
}
}
