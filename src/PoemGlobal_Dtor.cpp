#include "game/mem_funcs.h"
#include "game/poem_global_funcs.h"

void PoemGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
