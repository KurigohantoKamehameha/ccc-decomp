#include "game/anim_arc_entry_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

int *AnimArcEntry_Ctor(int *entry)
{
    entry[0] = 0;
    memset(entry + 1, 0, 0x7C);
    return entry;
}

void AnimArcEntry_Dtor(void *entry, int flag)
{
    if (entry && (flag & 1))
        Mem_Free(entry);
}
