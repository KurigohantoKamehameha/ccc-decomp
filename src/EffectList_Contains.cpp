#include "game/effect_list_funcs.h"

struct E {
    int a, b, c;
    char pad[0x170 - 12];
};

struct G {
    E *tab;
    int n;
};

static inline int Full(E *e)
{
    return e->a && e->b && e->c;
}

static inline int Ok(E *e)
{
    int r = 0;
    if (e)
        r = Full(e);
    return r;
}

int EffectList_Contains(void *g, void *p)
{
    int i;
    if (((G *)g)->tab) {
        for (i = 0; i < ((G *)g)->n; i++) {
            if (&((G *)g)->tab[i] == ((E *)p) && Ok(&((G *)g)->tab[i]))
                return 1;
        }
    }
    return 0;
}
