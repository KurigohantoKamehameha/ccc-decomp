#include "game/equip_funcs.h"
#include "game/shop_funcs.h"
#include "game/shop_globals.h"

extern "C" {
struct R {
    int a, b, c, d;
    int e[3];
};

int Shop_CountOwnedEquips(Shop *shop)
{
    struct R *list = (R *)g_ShopFiles.stock;
    int n = g_ShopFiles.stockCount;
    int i;
    int c = 0;
    for (i = 0; i < n; i++) {
        if (Shop_IsEntryAvailable(shop, i) && Equip_Find(list[i].a, list[i].b))
            c++;
    }
    return c;
}
}
