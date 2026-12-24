#include "game/libc_funcs.h"
#include "game/palette256x32_funcs.h"

void *Palette256x32_Ctor(void *p)
{
    memset(p, -1, 0x400);
    return p;
}
