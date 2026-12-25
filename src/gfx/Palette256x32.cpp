#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/palette256x32_funcs.h"

void *Palette256x32_Ctor(void *palette)
{
    memset(palette, -1, 0x400);
    return palette;
}

void Palette256x32_Dtor(void *palette, int flag)
{
    if (palette && (flag & 1))
        Mem_Free(palette);
}
