#include "game/block_heap_funcs.h"
#include "game/heap_funcs.h"

void Heap_FreeOrFail(void *h, void *p)
{
    BlockHeap_Free(h, p);
}
