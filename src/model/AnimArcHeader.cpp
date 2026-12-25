#include "game/anim_arc_header_funcs.h"
#include "game/mem_funcs.h"

int *AnimArcHeader_Ctor(int *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 4;
    p[3] = 0;
    p[4] = 0x20;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    return p;
}

void AnimArcHeader_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
