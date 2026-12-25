#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/palette256x32_funcs.h"

void *Palette256x32_Ctor(void *p)
{
    memset(p, -1, 0x400);
    return p;
}

void Palette256x32_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
