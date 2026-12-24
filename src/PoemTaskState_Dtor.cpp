#include "game/mem_funcs.h"
#include "game/poem_task_state_funcs.h"

void PoemTaskState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
