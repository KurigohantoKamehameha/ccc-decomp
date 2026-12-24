#include "game/funcs.h"
struct Model;
extern "C" char D_089BE520[];

extern "C" void *Model_NewMemoryOrFail(Model *model, unsigned int size)
{
    return Heap_NewOrFail(Heap_Get(3), size, 0x23, 0x10, D_089BE520, 0x382);
}
