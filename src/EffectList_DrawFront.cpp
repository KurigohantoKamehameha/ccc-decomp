#include "game/effect_list.h"
#include "game/effect_funcs.h"
#include "game/effect_list_funcs.h"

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

void EffectList_DrawFront(EffectList *effectList)
{
    int i;
    if (!((struct E *)effectList->effects))
        return;
    for (i = 0; i < effectList->count; i++) {
        struct E *e = &((struct E *)effectList->effects)[i];
        int ok = e ? (e->a && e->b && e->c) : 0;
        if (ok) {
            int h = e->hide;
            if (h == 0)
                Effect_Draw((Effect *)e);
        }
    }
}
}
