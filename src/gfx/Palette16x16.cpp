#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/palette16x16_funcs.h"

void *Palette16x16_Ctor(void *p)
{
    memset(p, -1, 0x20);
    return p;
}

void Palette16x16_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
