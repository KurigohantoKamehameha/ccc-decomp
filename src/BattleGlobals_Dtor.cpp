#include "game/battle_globals_funcs.h"
#include "game/mem_funcs.h"

void BattleGlobals_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
