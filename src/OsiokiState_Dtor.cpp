#include "game/mem_funcs.h"
#include "game/osioki_state_funcs.h"

void OsiokiState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
