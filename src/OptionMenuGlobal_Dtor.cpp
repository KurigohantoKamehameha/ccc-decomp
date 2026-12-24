#include "game/funcs.h"

extern "C" void OptionMenuGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
