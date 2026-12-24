#include "game/shop_funcs.h"
#include "game/shop_globals.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int g_ShopGlobalDtorNode;

void Shop_StaticInit(void)
{
    *((int *)(((signed char *)(&g_ShopFiles)) + 0x10)) =
        (*((int *)(((signed char *)(&g_ShopFiles)) + 0xC)) =
                (*((int *)(((signed char *)(&g_ShopFiles)) + 8)) =
                        (*((int *)(((signed char *)(&g_ShopFiles)) + 4)) =
                                (*((int *)(((signed char *)(&g_ShopFiles)) + 0)) = 0))));
    __record_needed_destruction(&g_ShopGlobalDtorNode, (int *)&g_ShopFiles);
}
}
