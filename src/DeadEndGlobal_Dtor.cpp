#include "game/dead_end_global_funcs.h"
#include "game/mem_funcs.h"

void DeadEndGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
