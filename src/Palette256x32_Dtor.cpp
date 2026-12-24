#include "game/funcs.h"

extern "C" void Palette256x32_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
