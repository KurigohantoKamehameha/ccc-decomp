#include "game/block_heap.h"
#include "game/block_heap_funcs.h"
#include "game/block_heap_globals.h"
#include "game/libc_funcs.h"

int BlockHeap_Create(BlockHeap *blockHeap, int size, int q)
{
    BlockHeapBlock *block = (BlockHeapBlock *)memalign(0x40, size);
    memset(block, 0xCD, size);
    if (block) {
        blockHeap->size = size;
        blockHeap->freeSize = size;
        blockHeap->head.size = 0x54;
        blockHeap->head.magic = 0xB3;
        blockHeap->head.flags = 1;
        blockHeap->head.prev = block;
        blockHeap->head.next = block;
        blockHeap->current = &blockHeap->head;
        blockHeap->isExternal = q;
        block->size = size;
        block->magic = 0xB3;
        block->flags = 0;
        block->prev = &blockHeap->head;
        block->next = &blockHeap->head;
        block->owner = blockHeap;
        block->guard[0] = 0xCDCDCDCD;
        block->guard[1] = 0xCDCDCDCD;
        block->guard[2] = 0xCDCDCDCD;
        block->guard[3] = 0xCDCDCDCD;
        return 1;
    }
    return 0;
}

static inline char *Al(char *a, int al)
{
    return (char *)((int)(a + al + 0x58 + al - 1) & -al);
}

void *BlockHeap_NewFront(BlockHeap *blockHeap, int size0, int unit, const char *file, int line)
{
    int sz = (int)Al((char *)size0, unit);
    BlockHeapBlock *block = blockHeap->current;
    do {
        if (!(block->flags & 1) && block->size >= sz) {
            unsigned int rem = block->size - sz;
            if (rem >= 0x69) {
                BlockHeapBlock *q = (BlockHeapBlock *)((char *)block + sz);
                q->size = rem;
                q->magic = 0xB3;
                q->flags = 0;
                q->guard[0] = 0xCDCDCDCD;
                q->guard[1] = 0xCDCDCDCD;
                q->guard[2] = 0xCDCDCDCD;
                q->guard[3] = 0xCDCDCDCD;
                block->next->prev = q;
                q->next = block->next;
                block->next = q;
                q->prev = block;
                block->size = sz;
                block->flags = 1;
            } else {
                block->flags = 1;
            }
            block->owner = blockHeap;
            int len = strlen(file);
            if (len > 16)
                len = 16;
            sprintf(block->name, D_089BE6A0, &file[strlen(file) - len], line, size0);
            blockHeap->current = block;
            int off = (((int)block + unit + 87) & -unit) - (int)block - 88;
            char *p = (char *)block + off + 88;
            p[-4] = off;
            memset(p, 0xCD, size0);
            blockHeap->freeSize -= block->size;
            return p;
        }
        block = block->next;
    } while (block != blockHeap->current);
    return 0;
}

static inline void Init(BlockHeapBlock *block, int size, int flags)
{
    block->size = size;
    block->magic = 0xB3;
    block->flags = flags;
    block->guard[0] = 0xCDCDCDCD;
    block->guard[1] = 0xCDCDCDCD;
    block->guard[2] = 0xCDCDCDCD;
    block->guard[3] = 0xCDCDCDCD;
}

void *BlockHeap_NewBack(BlockHeap *blockHeap, int size0, int unit, const char *file, int line)
{
    int sz = (int)Al((char *)size0, unit);
    BlockHeapBlock *end = ((BlockHeapBlock *)&blockHeap->head);
    BlockHeapBlock *block = end->prev;
    while (block != end) {
        if (!(block->flags & 1) && block->size >= sz) {
            unsigned int rem = block->size - sz;
            if (rem >= 0x69) {
                BlockHeapBlock *q = (BlockHeapBlock *)((char *)block + block->size - sz);
                Init(q, sz, 3);
                block->next->prev = q;
                q->next = block->next;
                block->next = q;
                q->prev = block;
                block->size -= sz;
                block = q;
            } else {
                block->flags = 3;
            }
            block->owner = blockHeap;
            int len = strlen(file);
            if (len > 16)
                len = 16;
            sprintf(block->name, D_089BE6A0, &file[strlen(file) - len], line, size0);
            int off = (((int)block + unit + 87) & -unit) - (int)block - 88;
            char *p = (char *)block + off + 88;
            p[-4] = off;
            blockHeap->freeSize -= block->size;
            return p;
        }
        block = block->prev;
    }
    return 0;
}

char *BlockHeap_GetBlockSize(char *a, int al)
{
    return (char *)((int)(a + al + 0x58 + al - 1) & -al);
}

int BlockHeap_GetFreeSize(BlockHeap *blockHeap)
{
    return blockHeap->freeSize;
}

int BlockHeap_Init(BlockHeap *blockHeap, BlockHeapBlock *blockHeapBlock, int size, int p3)
{
    struct BlockHeap *pa = blockHeap;
    struct BlockHeapBlock *pb = blockHeapBlock;
    memset(pb, 0xCD, size);
    if (!pb)
        return 0;
    blockHeap->size = size;
    blockHeap->freeSize = size;
    blockHeap->isExternal = p3;
    blockHeap->head.size = 0x54;
    blockHeap->head.magic = 0xB3;
    blockHeap->head.flags = 1;
    blockHeap->head.prev = pb;
    blockHeap->head.next = pb;
    blockHeap->current = (BlockHeapBlock *)&blockHeap->head.guard[0];
    pb->size = size;
    pb->magic = 0xB3;
    pb->flags = 0;
    pb->prev = (BlockHeapBlock *)&blockHeap->head.guard[0];
    pb->next = (BlockHeapBlock *)&blockHeap->head.guard[0];
    pb->owner = blockHeap;
    pb->guard[0] = 0xCDCDCDCD;
    pb->guard[1] = 0xCDCDCDCD;
    pb->guard[2] = 0xCDCDCDCD;
    pb->guard[3] = 0xCDCDCDCD;
    return 1;
}
