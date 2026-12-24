#include "game/block_heap.h"
#include "game/block_heap_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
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
}
