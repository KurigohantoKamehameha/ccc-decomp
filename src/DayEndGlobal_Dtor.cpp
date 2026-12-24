#include "game/funcs.h"

extern "C" void DayEndGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
