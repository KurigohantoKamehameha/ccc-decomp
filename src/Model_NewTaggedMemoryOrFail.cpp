#include "game/funcs.h"
#include "game/protos.h"
extern "C" char D_089BE520[];

extern "C" void *Model_NewTaggedMemoryOrFail(void *x, unsigned int size)
{
    return Heap_NewTaggedOrFail(Heap_Get(3), size, 0x23, 0x10, D_089BE520, 0x38F);
}
