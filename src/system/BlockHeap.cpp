#include "game/block_heap.h"
#include "game/block_heap_funcs.h"
#include "game/block_heap_globals.h"
#include "game/libc_funcs.h"

int BlockHeap_Create(BlockHeap *blockHeap, int size, int q)
{
    BlockHeapBlock *b = (BlockHeapBlock *)memalign(0x40, size);
    memset(b, 0xCD, size);
    if (b) {
        blockHeap->size = size;
        blockHeap->freeSize = size;
        blockHeap->head.size = 0x54;
        blockHeap->head.magic = 0xB3;
        blockHeap->head.flags = 1;
        blockHeap->head.prev = b;
        blockHeap->head.next = b;
        blockHeap->current = &blockHeap->head;
        blockHeap->isExternal = q;
        b->size = size;
        b->magic = 0xB3;
        b->flags = 0;
        b->prev = &blockHeap->head;
        b->next = &blockHeap->head;
        b->owner = blockHeap;
        b->guard[0] = 0xCDCDCDCD;
        b->guard[1] = 0xCDCDCDCD;
        b->guard[2] = 0xCDCDCDCD;
        b->guard[3] = 0xCDCDCDCD;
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
    BlockHeapBlock *b = blockHeap->current;
    do {
        if (!(b->flags & 1) && b->size >= sz) {
            unsigned int rem = b->size - sz;
            if (rem >= 0x69) {
                BlockHeapBlock *q = (BlockHeapBlock *)((char *)b + sz);
                q->size = rem;
                q->magic = 0xB3;
                q->flags = 0;
                q->guard[0] = 0xCDCDCDCD;
                q->guard[1] = 0xCDCDCDCD;
                q->guard[2] = 0xCDCDCDCD;
                q->guard[3] = 0xCDCDCDCD;
                b->next->prev = q;
                q->next = b->next;
                b->next = q;
                q->prev = b;
                b->size = sz;
                b->flags = 1;
            } else {
                b->flags = 1;
            }
            b->owner = blockHeap;
            int len = strlen(file);
            if (len > 16)
                len = 16;
            sprintf(b->name, D_089BE6A0, &file[strlen(file) - len], line, size0);
            blockHeap->current = b;
            int off = (((int)b + unit + 87) & -unit) - (int)b - 88;
            char *p = (char *)b + off + 88;
            p[-4] = off;
            memset(p, 0xCD, size0);
            blockHeap->freeSize -= b->size;
            return p;
        }
        b = b->next;
    } while (b != blockHeap->current);
    return 0;
}

static inline void Init(BlockHeapBlock *q, int size, int flags)
{
    q->size = size;
    q->magic = 0xB3;
    q->flags = flags;
    q->guard[0] = 0xCDCDCDCD;
    q->guard[1] = 0xCDCDCDCD;
    q->guard[2] = 0xCDCDCDCD;
    q->guard[3] = 0xCDCDCDCD;
}

void *BlockHeap_NewBack(BlockHeap *blockHeap, int size0, int unit, const char *file, int line)
{
    int sz = (int)Al((char *)size0, unit);
    BlockHeapBlock *end = ((BlockHeapBlock *)&blockHeap->head);
    BlockHeapBlock *b = end->prev;
    while (b != end) {
        if (!(b->flags & 1) && b->size >= sz) {
            unsigned int rem = b->size - sz;
            if (rem >= 0x69) {
                BlockHeapBlock *q = (BlockHeapBlock *)((char *)b + b->size - sz);
                Init(q, sz, 3);
                b->next->prev = q;
                q->next = b->next;
                b->next = q;
                q->prev = b;
                b->size -= sz;
                b = q;
            } else {
                b->flags = 3;
            }
            b->owner = blockHeap;
            int len = strlen(file);
            if (len > 16)
                len = 16;
            sprintf(b->name, D_089BE6A0, &file[strlen(file) - len], line, size0);
            int off = (((int)b + unit + 87) & -unit) - (int)b - 88;
            char *p = (char *)b + off + 88;
            p[-4] = off;
            blockHeap->freeSize -= b->size;
            return p;
        }
        b = b->prev;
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
