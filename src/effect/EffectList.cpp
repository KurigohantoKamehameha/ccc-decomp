#include "game/effect_list.h"
#include "game/effect.h"
#include "game/effect_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_list_funcs.h"
#include "game/vfpu_funcs.h"

void EffectList_Create(unsigned int *effectList, int count)
{
    unsigned int effects;

    effects = (unsigned int)EffectHeap_New(count * 0x170);
    *effectList = effects;
    sceVfpuMemset((unsigned char *)effects, 0, count * 0x170);
    effectList[1] = count;
    effectList[2] = 0;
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
                Holder holder(off, i);
                Effect_Release((Effect *)((char *)effectList->effects + off));
                i = holder.i;
                off = holder.off;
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

void EffectList_Update(EffectList *effectList, float dt)
{
    int i;
    if (!((struct Effect *)effectList->effects))
        return;
    for (i = 0; i < effectList->count; i++) {
        struct Effect *effect = &((struct Effect *)effectList->effects)[i];
        int ok = effect ? (effect->data && effect->list && effect->tracks) : 0;
        if (ok)
            Effect_Update(effect, dt);
    }
}

struct EffectFlagView {
    void *data;
    void *list;
    void *tracks;
    char pad[0x90 - 12];
    unsigned short lo : 14;
    unsigned short hide : 1;
    unsigned short overlay : 1;
    char pad2[0x170 - 0x92];
};

void EffectList_DrawFront(EffectList *effectList)
{
    int i;
    if (!effectList->effects)
        return;
    for (i = 0; i < effectList->count; i++) {
        EffectFlagView *effect = &((EffectFlagView *)effectList->effects)[i];
        int ok = effect ? (effect->data && effect->list && effect->tracks) : 0;
        if (ok) {
            int hide = effect->hide;
            if (hide == 0)
                Effect_Draw((Effect *)effect);
        }
    }
}

void EffectList_DrawBack(EffectList *effectList)
{
    int i;
    if (!effectList->effects)
        return;
    for (i = 0; i < effectList->count; i++) {
        EffectFlagView *effect = &((EffectFlagView *)effectList->effects)[i];
        int ok = effect ? (effect->data && effect->list && effect->tracks) : 0;
        if (ok) {
            int hide = effect->hide;
            if (hide == 1)
                Effect_Draw((Effect *)effect);
        }
    }
}

void EffectList_DrawOverlay(EffectList *effectList)
{
    int i;
    if (!effectList->effects)
        return;
    for (i = 0; i < effectList->count; i++) {
        EffectFlagView *effect = &((EffectFlagView *)effectList->effects)[i];
        int ok = effect ? (effect->data && effect->list && effect->tracks) : 0;
        if (ok && effect->overlay == 1)
            Effect_Draw((Effect *)effect);
    }
}

struct EffectContainsEntry {
    int a, b, c;
    char pad[0x170 - 12];
};

static inline int Effect_HasRefs(EffectContainsEntry *effect)
{
    return effect->a && effect->b && effect->c;
}

static inline int Effect_IsActive(EffectContainsEntry *effect)
{
    int r = 0;
    if (effect)
        r = Effect_HasRefs(effect);
    return r;
}

struct EffectListView {
    EffectContainsEntry *tab;
    int n;
};

int EffectList_Contains(void *effectList, void *effect)
{
    int i;
    if (((EffectListView *)effectList)->tab) {
        for (i = 0; i < ((EffectListView *)effectList)->n; i++) {
            if (&((EffectListView *)effectList)->tab[i] == ((EffectContainsEntry *)effect) &&
                Effect_IsActive(&((EffectListView *)effectList)->tab[i]))
                return 1;
        }
    }
    return 0;
}

unsigned short EffectList_GetLightOffset(void *entry)
{
    return (*(unsigned short *)((char *)entry + -2));
}
