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
    Arena *arena;
    D_08AF08A8 = buf;
    D_08A2A3B4 = size;
    memset(D_08AF08A8, 0, D_08A2A3B4);
    arena = (Arena *)D_08AF08A8;
    size = D_08A2A3B4;
    g_EffectHeap = (EffectHeapBlock *)arena;
    arena->size = size;
    arena->self = arena;
    arena->magic = 0xBCBCBCBC;
}

void *EffectHeap_New(unsigned int n)
{
    unsigned int size = (n + 31) & ~15;
    void *r = 0;
    int wrapped = 0;
    EffectHeapBlock *head = g_EffectHeap;
    EffectHeapBlock *prev = head;
    EffectHeapBlock *block = prev->next;
    for (;;) {
        if (block->size >= size) {
            if (block->size == size) {
                prev->next = block->next;
            } else {
                block->size -= size;
                block = (EffectHeapBlock *)((char *)block + block->size);
                block->size = size;
            }
            r = block + 1;
            g_EffectHeap = prev;
            block->magic = 0xABABABAB;
            break;
        }
        if (block == block->next)
            break;
        if (head->next == block) {
            if (wrapped)
                break;
            wrapped = 1;
        }
        prev = block;
        block = block->next;
    }
    return r;
}

void EffectHeap_Free(void *ap)
{
    EffectHeapBlock *bp;
    EffectHeapBlock *block;
    if (ap == 0)
        return;
    bp = (EffectHeapBlock *)ap - 1;
    if (bp->magic != 0xABABABAB)
        return;
    for (block = g_EffectHeap; !(bp > block && bp < block->next); block = block->next)
        if (block >= block->next && (bp > block || bp < block->next))
            break;
    if ((EffectHeapBlock *)((char *)bp + bp->size) == block->next) {
        bp->size += block->next->size;
        bp->next = block->next->next;
        bp->magic = 0xBCBCBCBC;
        if (block == block->next) {
            bp->next = bp;
            g_EffectHeap = bp;
            return;
        }
    } else {
        bp->next = block->next;
        bp->magic = 0xBCBCBCBC;
    }
    if ((EffectHeapBlock *)((char *)block + block->size) == bp) {
        block->size += bp->size;
        block->next = bp->next;
    } else {
        block->next = bp;
    }
    g_EffectHeap = block;
}
