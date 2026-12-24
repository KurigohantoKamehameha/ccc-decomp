#include "game/mem_funcs.h"
#include "game/number_funcs.h"

void Number_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
