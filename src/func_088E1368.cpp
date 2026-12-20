#include "game/funcs.h"

extern "C" void func_088E1368(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
