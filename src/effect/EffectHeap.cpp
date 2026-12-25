#include "game/effect_heap.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_heap_globals.h"
#include "game/libc_funcs.h"

extern "C" {
extern char *D_08AF08A8;
extern int D_08A2A3B4;
}

typedef struct Arena {
    void *self;
    int size;
    int magic;
} Arena;

void EffectHeap_Init(char *buf, int size)
{
    Arena *a;
    D_08AF08A8 = buf;
    D_08A2A3B4 = size;
    memset(D_08AF08A8, 0, D_08A2A3B4);
    a = (Arena *)D_08AF08A8;
    size = D_08A2A3B4;
    g_EffectHeap = (EffectHeapBlock *)a;
    a->size = size;
    a->self = a;
    a->magic = 0xBCBCBCBC;
}

void *EffectHeap_New(unsigned int n)
{
    unsigned int size = (n + 31) & ~15;
    void *r = 0;
    int wrapped = 0;
    EffectHeapBlock *head = g_EffectHeap;
    EffectHeapBlock *prev = head;
    EffectHeapBlock *p = prev->next;
    for (;;) {
        if (p->size >= size) {
            if (p->size == size) {
                prev->next = p->next;
            } else {
                p->size -= size;
                p = (EffectHeapBlock *)((char *)p + p->size);
                p->size = size;
            }
            r = p + 1;
            g_EffectHeap = prev;
            p->magic = 0xABABABAB;
            break;
        }
        if (p == p->next)
            break;
        if (head->next == p) {
            if (wrapped)
                break;
            wrapped = 1;
        }
        prev = p;
        p = p->next;
    }
    return r;
}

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
