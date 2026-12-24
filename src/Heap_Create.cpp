#include "game/block_heap_funcs.h"
#include "game/heap_funcs.h"

int Heap_Create(int a, int b, int c)
{
    return BlockHeap_Create((BlockHeap *)a, c, 0);
}
