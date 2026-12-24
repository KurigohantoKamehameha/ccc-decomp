#include "game/battle_prop_funcs.h"
#include "game/mem_funcs.h"

void BattleProp_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
