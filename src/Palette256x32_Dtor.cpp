#include "game/mem_funcs.h"
#include "game/palette256x32_funcs.h"

void Palette256x32_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
