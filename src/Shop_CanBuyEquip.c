#include "game/save.h"
#include "game/shop.h"
extern int Shop_IsSoldOut(int, int);
extern int Inventory_GetFreeSpace(int, int);
int Shop_CanBuyEquip(Shop *item, int count, int *remaining)
{
    if (item && Inventory_GetFreeSpace(item->f0, item->f4) > 0 && !Shop_IsSoldOut(item->f0, item->f4)) {
        int price = (*(int *)&item->indicator.mob) * count;
        int money = g_Save.money;
        if (remaining)
            *remaining = money - price;
        if (money > 0)
            return money >= price;
    }
    return 0;
}
