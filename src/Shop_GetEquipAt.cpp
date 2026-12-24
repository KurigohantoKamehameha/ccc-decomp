#include "game/equip_funcs.h"
#include "game/shop_funcs.h"
#include "game/shop_globals.h"

extern "C" {
typedef struct E
{
    int kind, id;
    char p[0x14];
} E;

void *Shop_GetEquipAt(Shop *cat, int n)
{
    int count = g_ShopFiles.stockCount;
    E *e = (E *)g_ShopFiles.stock;
    int i, k = 0;
    for (i = 0; i < count; i++) {
        if (Shop_IsEntryAvailable(cat, i)) {
            void *r = Equip_Find(e[i].kind, e[i].id);
            if (r) {
                if (k == n)
                    return r;
                k++;
            }
        }
    }
    return 0;
}
}
