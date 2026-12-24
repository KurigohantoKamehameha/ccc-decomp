#include "game/mem_funcs.h"
#include "game/shop_state_funcs.h"

void ShopState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
