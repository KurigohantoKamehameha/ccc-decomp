#include "game/mem_funcs.h"
#include "game/shop_global_funcs.h"

void ShopGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
