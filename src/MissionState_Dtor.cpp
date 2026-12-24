#include "game/mem_funcs.h"
#include "game/mission_state_funcs.h"

void MissionState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
