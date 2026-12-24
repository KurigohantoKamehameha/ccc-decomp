#include "game/mem_funcs.h"
#include "game/mission_global_funcs.h"

void MissionGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
