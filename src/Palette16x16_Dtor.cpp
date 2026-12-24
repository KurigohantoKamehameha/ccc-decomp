#include "game/mem_funcs.h"
#include "game/palette16x16_funcs.h"

void Palette16x16_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
