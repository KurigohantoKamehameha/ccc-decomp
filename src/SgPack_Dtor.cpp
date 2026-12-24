#include "game/mem_funcs.h"
#include "game/sg_pack_funcs.h"

void SgPack_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
