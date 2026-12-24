#include "game/heap_funcs.h"
#include "game/material_anim_funcs.h"

void MaterialAnim_Dtor(void *r, int flag)
{
    if (r) {
        MaterialAnim_Release((MaterialAnim *)r);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), r);
    }
}
