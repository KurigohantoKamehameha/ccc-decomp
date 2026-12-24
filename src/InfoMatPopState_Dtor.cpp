#include "game/info_mat_pop_state_funcs.h"
#include "game/mem_funcs.h"

void InfoMatPopState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
