#include "game/funcs.h"
extern "C" char D_089BE520[];

extern "C" void *Model_NewMemoryOrFail(void *x, unsigned int size)
{
    return Heap_NewOrFail(Heap_Get(3), size, 0x23, 0x10, D_089BE520, 0x382);
}
