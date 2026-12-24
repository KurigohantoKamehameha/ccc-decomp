#include "game/anim_arc_header_funcs.h"
#include "game/mem_funcs.h"

void AnimArcHeader_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
