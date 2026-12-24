#include "game/heap_funcs.h"
#include "game/model_funcs.h"
#include "game/model_globals.h"

void *Model_NewTaggedMemoryOrFail(Model *model, unsigned int size)
{
    return Heap_NewTaggedOrFail(Heap_Get(3), size, 0x23, 0x10, D_089BE520, 0x38F);
}
