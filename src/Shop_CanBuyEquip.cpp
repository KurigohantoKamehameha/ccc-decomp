#include "game/save.h"
#include "game/item_param.h"
#include "game/inventory_funcs.h"
#include "game/shop_funcs.h"

extern "C" {
int Shop_CanBuyEquip(EquipParam *item, int count, int *remaining)
{
    if (item && Inventory_GetFreeSpace(item->category, item->id) > 0 && !Shop_IsSoldOut(item->category, item->id)) {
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
