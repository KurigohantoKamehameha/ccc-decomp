#include "game/fixed_pool_funcs.h"
#include "game/mem_funcs.h"

void FixedPool_Delete(void *p)
{
    Mem_FreeHeap3(p);
}
