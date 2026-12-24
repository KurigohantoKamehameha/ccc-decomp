#include "game/mem_funcs.h"
#include "game/minimap_flags_funcs.h"

void MinimapFlags_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
