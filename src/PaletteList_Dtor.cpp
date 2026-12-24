#include "game/mem_funcs.h"
#include "game/palette_list_funcs.h"

void PaletteList_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
