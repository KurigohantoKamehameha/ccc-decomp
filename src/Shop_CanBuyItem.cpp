#include "game/save.h"
#include "game/item_param.h"

extern "C" {
extern int Shop_IsSoldOut(int, int);
extern int Inventory_GetFreeSpace(int, int);

int Shop_CanBuyItem(ItemParam *item, int count, int *remaining)
{
    if (item && !Shop_IsSoldOut(item->category, item->id) && Inventory_GetFreeSpace(item->category, item->id) > 0) {
        int price = item->price * count;
        int money = g_Save.money;
        if (remaining)
            *remaining = money - price;
        if (money > 0)
            return money >= price;
    }
    return 0;
}
}
