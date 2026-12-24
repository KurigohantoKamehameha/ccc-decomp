#include "game/install_entry_funcs.h"
#include "game/mem_funcs.h"

void InstallEntry_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
