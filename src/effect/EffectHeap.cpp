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

void EffectHeap_Init(char *buffer, int size)
{
    Arena *arena;
    D_08AF08A8 = buffer;
    D_08A2A3B4 = size;
    memset(D_08AF08A8, 0, D_08A2A3B4);
    arena = (Arena *)D_08AF08A8;
    size = D_08A2A3B4;
    g_EffectHeap = (EffectHeapBlock *)arena;
    arena->size = size;
    arena->self = arena;
    arena->magic = 0xBCBCBCBC;
}

void *EffectHeap_New(unsigned int requestedSize)
{
    unsigned int size = (requestedSize + 31) & ~15;
    void *result = 0;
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
            result = block + 1;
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
    return result;
}

void EffectHeap_Free(void *ptr)
{
    EffectHeapBlock *header;
    EffectHeapBlock *block;
    if (ptr == 0)
        return;
    header = (EffectHeapBlock *)ptr - 1;
    if (header->magic != 0xABABABAB)
        return;
    for (block = g_EffectHeap; !(header > block && header < block->next); block = block->next)
        if (block >= block->next && (header > block || header < block->next))
            break;
    if ((EffectHeapBlock *)((char *)header + header->size) == block->next) {
        header->size += block->next->size;
        header->next = block->next->next;
        header->magic = 0xBCBCBCBC;
        if (block == block->next) {
            header->next = header;
            g_EffectHeap = header;
            return;
        }
    } else {
        header->next = block->next;
        header->magic = 0xBCBCBCBC;
    }
    if ((EffectHeapBlock *)((char *)block + block->size) == header) {
        block->size += header->size;
        block->next = header->next;
    } else {
        block->next = header;
    }
    g_EffectHeap = block;
}
