#include "game/item_funcs.h"
#include "game/shop_funcs.h"
#include "game/shop_globals.h"

extern "C" {
struct R {
    int a, b, c, d;
    int e[3];
};

int Shop_IsItemEntryKind2(Shop *shop, ItemParam *item)
{
    struct R *list = (R *)g_ShopFiles.stock;
    int n = g_ShopFiles.stockCount;
    int i;
    for (i = 0; i < n; i++) {
        if (Shop_IsEntryAvailable(shop, i)) {
            struct R *r = &list[i];
            if (Item_Find(r->a, r->b) == item)
                return r->d == 2;
        }
    }
    return 0;
}
}
