#include "game/libc_funcs.h"
#include "game/palette16x16_funcs.h"

void *Palette16x16_Ctor(void *p)
{
    memset(p, -1, 0x20);
    return p;
}
