#include "game/mem_funcs.h"
#include "game/sg_state_funcs.h"

void SgState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
