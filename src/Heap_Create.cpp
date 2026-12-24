#include "game/block_heap_funcs.h"
#include "game/heap_funcs.h"

void Heap_Create(int a, int b, int c)
{
    BlockHeap_Create((BlockHeap *)a, c, 0);
}
