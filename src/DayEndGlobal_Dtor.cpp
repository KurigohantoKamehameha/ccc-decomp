#include "game/day_end_global_funcs.h"
#include "game/mem_funcs.h"

void DayEndGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
