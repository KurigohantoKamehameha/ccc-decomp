#include "game/effect_list.h"
#include "game/effect.h"
#include "game/effect_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_list_funcs.h"
#include "game/vfpu_funcs.h"

void EffectList_Create(unsigned int *param_1, int param_2)
{
    unsigned int uVar1;

    uVar1 = (unsigned int)EffectHeap_New(param_2 * 0x170);
    *param_1 = uVar1;
    sceVfpuMemset((unsigned char *)uVar1, 0, param_2 * 0x170);
    param_1[1] = param_2;
    param_1[2] = 0;
}

struct Holder {
    int off;
    int i;

    Holder(int o, int k)
    {
        i = k;
        off = o;
    }
};

void EffectList_Destroy(EffectList *effectList)
{
    int i, off;
    if (effectList->effects) {
        i = 0;
        if (i < effectList->count) {
            off = 0;
            do {
                Holder h(off, i);
                Effect_Release((Effect *)((char *)effectList->effects + off));
                i = h.i;
                off = h.off;
                i++;
                off += 0x170;
            } while (i < effectList->count);
        }
        if (effectList->effects) {
            EffectHeap_Free(effectList->effects);
            effectList->effects = 0;
        }
    }
}

int EffectList_GetCount(EffectList *effectList)
{
    if (effectList == 0) {
        return 0;
    }
    return effectList->used;
}

void EffectList_Update(EffectList *effectList, float t)
{
    int i;
    if (!((struct Effect *)effectList->effects))
        return;
    for (i = 0; i < effectList->count; i++) {
        struct Effect *effect = &((struct Effect *)effectList->effects)[i];
        int ok = effect ? (effect->data && effect->list && effect->tracks) : 0;
        if (ok)
            Effect_Update(effect, t);
    }
}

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

void EffectList_DrawBack(EffectList *effectList)
{
    int i;
    if (!((struct E *)effectList->effects))
        return;
    for (i = 0; i < effectList->count; i++) {
        struct E *e = &((struct E *)effectList->effects)[i];
        int ok = e ? (e->a && e->b && e->c) : 0;
        if (ok) {
            int h = e->hide;
            if (h == 1)
                Effect_Draw((Effect *)e);
        }
    }
}

void EffectList_DrawOverlay(EffectList *effectList)
{
    int i;
    if (!((struct E *)effectList->effects))
        return;
    for (i = 0; i < effectList->count; i++) {
        struct E *e = &((struct E *)effectList->effects)[i];
        int ok = e ? (e->a && e->b && e->c) : 0;
        if (ok && e->off == 1)
            Effect_Draw((Effect *)e);
    }
}

struct ContainsE {
    int a, b, c;
    char pad[0x170 - 12];
};

struct G {
    ContainsE *tab;
    int n;
};

static inline int Full(ContainsE *e)
{
    return e->a && e->b && e->c;
}

static inline int Ok(ContainsE *e)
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
            if (&((G *)g)->tab[i] == ((ContainsE *)p) && Ok(&((G *)g)->tab[i]))
                return 1;
        }
    }
    return 0;
}

unsigned short EffectList_GetLightOffset(void *arg0)
{
    return (*(unsigned short *)((char *)arg0 + -2));
}
