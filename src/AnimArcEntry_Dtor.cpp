#include "game/anim_arc_entry_funcs.h"
#include "game/mem_funcs.h"

void AnimArcEntry_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
