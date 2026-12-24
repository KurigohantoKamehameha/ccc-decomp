#include "game/block_heap_funcs.h"
#include "game/heap_funcs.h"

void Heap_InitBlock(int a, int b, int c, int d, int arg4)
{
    BlockHeap_Init((BlockHeap *)b, (BlockHeapBlock *)a, d, 1);
}
