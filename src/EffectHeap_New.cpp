#include "game/effect_heap.h"
#include "game/effect_heap_funcs.h"

extern "C" {
extern EffectHeapBlock *g_EffectHeap;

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
}
