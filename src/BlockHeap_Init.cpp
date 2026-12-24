#include "game/block_heap.h"

extern "C" {
void *memset(void *, int, int);

int BlockHeap_Init(struct BlockHeap *a, struct BlockHeapBlock *b, int size, int p3)
{
    struct BlockHeap *pa = a;
    struct BlockHeapBlock *pb = b;
    memset(pb, 0xCD, size);
    if (!pb)
        return 0;
    a->size = size;
    a->freeSize = size;
    a->isExternal = p3;
    a->head.size = 0x54;
    a->head.magic = 0xB3;
    a->head.flags = 1;
    a->head.prev = pb;
    a->head.next = pb;
    a->current = (BlockHeapBlock *)&a->head.guard[0];
    pb->size = size;
    pb->magic = 0xB3;
    pb->flags = 0;
    pb->prev = (BlockHeapBlock *)&a->head.guard[0];
    pb->next = (BlockHeapBlock *)&a->head.guard[0];
    pb->owner = a;
    pb->guard[0] = 0xCDCDCDCD;
    pb->guard[1] = 0xCDCDCDCD;
    pb->guard[2] = 0xCDCDCDCD;
    pb->guard[3] = 0xCDCDCDCD;
    return 1;
}
}
