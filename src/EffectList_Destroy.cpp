#include "game/effect_list.h"
#include "game/effect.h"
#include "game/effect_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_list_funcs.h"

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
