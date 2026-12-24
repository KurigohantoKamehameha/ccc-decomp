#include "game/block_heap_funcs.h"
#include "game/heap_funcs.h"

void *Heap_NewTaggedOrFail(void *h, unsigned int size, int x, int align, const char *file, int line)
{
    return BlockHeap_NewBack((BlockHeap *)h, size, align, file, line);
}
