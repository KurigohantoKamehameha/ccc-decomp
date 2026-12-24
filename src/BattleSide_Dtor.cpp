#include "game/battle_side_funcs.h"
#include "game/mem_funcs.h"

void BattleSide_Dtor(Side *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
