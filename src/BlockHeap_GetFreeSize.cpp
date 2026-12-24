#include "game/block_heap.h"
#include "game/block_heap_funcs.h"

int BlockHeap_GetFreeSize(BlockHeap *blockHeap)
{
    return blockHeap->freeSize;
}
