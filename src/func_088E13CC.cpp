#include "game/funcs.h"

extern "C" void func_088E13CC(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
