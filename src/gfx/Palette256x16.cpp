#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/palette256x16_funcs.h"

void *Palette256x16_Ctor(void *p)
{
    memset(p, -1, 0x200);
    return p;
}

void Palette256x16_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
