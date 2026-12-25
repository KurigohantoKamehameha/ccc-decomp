#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/palette16x16_funcs.h"

void *Palette16x16_Ctor(void *palette)
{
    memset(palette, -1, 0x20);
    return palette;
}

void Palette16x16_Dtor(void *palette, int flag)
{
    if (palette && (flag & 1))
        Mem_Free(palette);
}
