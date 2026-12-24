#include "game/heap3_funcs.h"
#include "game/heap_funcs.h"

void Heap3_Delete(void *p)
{
    Heap_FreeOrFail(Heap_Get(3), p);
}
