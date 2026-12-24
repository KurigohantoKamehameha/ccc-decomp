#include "game/block_heap.h"

extern "C" int BlockHeap_GetFreeSize(BlockHeap *blockHeap)
{
    return blockHeap->freeSize;
}
