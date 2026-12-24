#include "game/mem_funcs.h"
#include "game/svt_select_state_funcs.h"

void SvtSelectState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
