#include "game/anim_arc_entry_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

int *AnimArcEntry_Ctor(int *p)
{
    p[0] = 0;
    memset(p + 1, 0, 0x7C);
    return p;
}

void AnimArcEntry_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
