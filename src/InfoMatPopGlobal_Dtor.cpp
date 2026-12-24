#include "game/info_mat_pop_global_funcs.h"
#include "game/mem_funcs.h"

void InfoMatPopGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
