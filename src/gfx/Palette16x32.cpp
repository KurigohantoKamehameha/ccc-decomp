#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/palette16x32_funcs.h"

void *Palette16x32_Ctor(void *palette)
{
    memset(palette, -1, 0x40);
    return palette;
}

void Palette16x32_Dtor(void *palette, int flag)
{
    if (palette && (flag & 1))
        Mem_Free(palette);
}
