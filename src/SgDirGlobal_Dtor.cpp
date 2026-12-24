#include "game/mem_funcs.h"
#include "game/sg_dir_global_funcs.h"

void SgDirGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
