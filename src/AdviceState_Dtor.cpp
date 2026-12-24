#include "game/advice_state_funcs.h"
#include "game/mem_funcs.h"

void AdviceState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
