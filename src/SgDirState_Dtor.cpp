#include "game/mem_funcs.h"
#include "game/sg_dir_state_funcs.h"

void SgDirState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
