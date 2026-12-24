#include "game/block_heap.h"

#ifdef __cplusplus
extern "C" {
#endif
void *memalign(int, int);
void *memset(void *, int, int);

int BlockHeap_Create(BlockHeap *h, int size, int q)
{
    BlockHeapBlock *b = (BlockHeapBlock *)memalign(0x40, size);
    memset(b, 0xCD, size);
    if (b) {
        h->size = size;
        h->freeSize = size;
        h->head.size = 0x54;
        h->head.magic = 0xB3;
        h->head.flags = 1;
        h->head.prev = b;
        h->head.next = b;
        h->current = &h->head;
        h->isExternal = q;
        b->size = size;
        b->magic = 0xB3;
        b->flags = 0;
        b->prev = &h->head;
        b->next = &h->head;
        b->owner = h;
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
