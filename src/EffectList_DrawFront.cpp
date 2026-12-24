#include "game/effect_list.h"

extern "C" {
struct E {
    void *a;
    void *b;
    void *c;
    char p[0x90 - 12];
    unsigned short f90lo : 14;
    unsigned short hide : 1;
    unsigned short off : 1;
    char q[0x170 - 0x92];
};

void Effect_Draw(struct E *);

void EffectList_DrawFront(struct EffectList *o)
{
    int i;
    if (!((struct E *)o->effects))
        return;
    for (i = 0; i < o->count; i++) {
        struct E *e = &((struct E *)o->effects)[i];
        int ok = e ? (e->a && e->b && e->c) : 0;
        if (ok) {
            int h = e->hide;
            if (h == 0)
                Effect_Draw(e);
        }
    }
}
}
