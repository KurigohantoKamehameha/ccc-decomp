#include "game/heap_funcs.h"
#include "game/model_funcs.h"

extern "C" {
void Model_FreeMemory(Model *unused, void *p)
{
    if (p)
        Heap_FreeOrFail(Heap_Get(3), p);
}
}
