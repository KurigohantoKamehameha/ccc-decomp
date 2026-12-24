#include "game/funcs.h"
struct Side;

extern "C" void BattleSide_Dtor(Side *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
