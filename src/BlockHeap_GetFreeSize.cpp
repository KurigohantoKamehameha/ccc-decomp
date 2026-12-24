#include "game/block_heap.h"

extern "C" int BlockHeap_GetFreeSize(BlockHeap *o)
{
    return o->freeSize;
}
