#include "game/mem_funcs.h"
#include "game/progress_state_funcs.h"

void ProgressState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
