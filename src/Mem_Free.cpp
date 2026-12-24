#include "game/heap_funcs.h"
#include "game/mem_funcs.h"

void Mem_Free(void *p)
{
    Heap_FreeOrFail(Heap_Get(3), p);
}
