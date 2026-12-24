#include "game/heap_funcs.h"
#include "game/mem_funcs.h"

extern "C" const char D_089BE000[];

void *Mem_NewArray(unsigned int size)
{
    return Heap_NewOrFail(Heap_Get(3), size, 2, 0x10, D_089BE000, 0x9D);
}
