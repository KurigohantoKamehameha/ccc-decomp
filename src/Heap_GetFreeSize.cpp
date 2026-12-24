#include "game/block_heap_funcs.h"
#include "game/heap_funcs.h"

int Heap_GetFreeSize(void *h)
{
    return BlockHeap_GetFreeSize((BlockHeap *)h);
}
