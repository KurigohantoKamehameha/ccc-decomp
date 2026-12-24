#include "game/effect_list.h"
#include "game/effect.h"
void Effect_Init(Effect *);
int Effect_Setup(Effect *, int, int, int, int);

static inline int Busy(Effect *e)
{
    if (!e)
        return 0;
    return e->data && e->list && e->tracks;
}

Effect *EffectList_New(EffectList *p, int a, int b, int c, int d)
{
    int i;
    if (p->used < p->count) {
        for (i = 0; i < p->count; i++) {
            if (Busy(&((Effect *)p->effects)[i]))
                continue;
            Effect_Init(&((Effect *)p->effects)[i]);
            if (Effect_Setup(&((Effect *)p->effects)[i], a, b, c, d)) {
                p->used++;
                return &((Effect *)p->effects)[i];
            }
        }
    }
    return 0;
}
