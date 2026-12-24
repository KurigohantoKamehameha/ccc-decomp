#include "game/block_heap.h"
#include "game/block_heap_funcs.h"
#include "game/libc_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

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
#ifdef __cplusplus
}
#endif
