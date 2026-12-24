#include "game/mem_funcs.h"
#include "game/sg_list_funcs.h"

void SgList_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
