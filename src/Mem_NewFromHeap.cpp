#include "game/heap_funcs.h"
#include "game/mem_funcs.h"

extern "C" const char D_089BE034[];

void *Mem_NewFromHeap(int heap, unsigned int size, int align)
{
    return Heap_NewOrFail(Heap_Get(heap), size, 1, align, D_089BE034, 0x123);
}
