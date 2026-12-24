#include "game/effect_heap.h"
#include "game/effect_heap_funcs.h"

extern "C" {
extern EffectHeapBlock *g_EffectHeap;

void EffectHeap_Free(void *ap)
{
    EffectHeapBlock *bp;
    EffectHeapBlock *p;
    if (ap == 0)
        return;
    bp = (EffectHeapBlock *)ap - 1;
    if (bp->magic != 0xABABABAB)
        return;
    for (p = g_EffectHeap; !(bp > p && bp < p->next); p = p->next)
        if (p >= p->next && (bp > p || bp < p->next))
            break;
    if ((EffectHeapBlock *)((char *)bp + bp->size) == p->next) {
        bp->size += p->next->size;
        bp->next = p->next->next;
        bp->magic = 0xBCBCBCBC;
        if (p == p->next) {
            bp->next = bp;
            g_EffectHeap = bp;
            return;
        }
    } else {
        bp->next = p->next;
        bp->magic = 0xBCBCBCBC;
    }
    if ((EffectHeapBlock *)((char *)p + p->size) == bp) {
        p->size += bp->size;
        p->next = bp->next;
    } else {
        p->next = bp;
    }
    g_EffectHeap = p;
}
}
