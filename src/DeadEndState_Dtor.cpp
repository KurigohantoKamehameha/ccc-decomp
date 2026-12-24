#include "game/dead_end_state_funcs.h"
#include "game/mem_funcs.h"

void DeadEndState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
