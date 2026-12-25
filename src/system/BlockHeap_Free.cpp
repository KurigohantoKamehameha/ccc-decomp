#include "game/block_heap.h"
#include "game/block_heap_funcs.h"
#include "game/block_heap_globals.h"
#include "game/libc_funcs.h"

extern unsigned char D_08A29A00;

void BlockHeap_Free(void *heap, void *ptr)
{
    BlockHeapBlock *temp;
    BlockHeapBlock *next;
    BlockHeapBlock *prev;
    BlockHeapBlock *block;

    block = (BlockHeapBlock *)((char *)ptr - ((signed char *)ptr)[-4] - 0x58);
    block->owner = 0;
    ((BlockHeap *)heap)->freeSize += block->size;
    if (D_08A29A00 == 1) {
        memset(ptr, 0xCD, block->size - ((char *)ptr - (char *)block));
    }
    next = block->prev;
    prev = block->next;
    if (!(next->flags & 1)) {
        prev->prev = next;
        next->next = block->next;
        temp = block->prev;
        temp->size += block->size;
        block = block->prev;
        prev = block->next;
    }
    if (!(prev->flags & 1)) {
        prev->next->prev = block;
        block->size += block->next->size;
        block->next = block->next->next;
    }
    if (!(block->flags & 2)) {
        ((BlockHeap *)heap)->current = block->prev;
    }
    block->flags = 0;
}
