#include "game/save.h"
typedef struct { int type, index; char pad[0x48]; int price; } Item;

extern int Shop_IsSoldOut(int, int);
extern int Inventory_GetFreeSpace(int, int);
int Shop_CanBuyEquip(Item *item, int count, int *remaining)
{
    if (item && Inventory_GetFreeSpace(item->type, item->index) > 0 && !Shop_IsSoldOut(item->type, item->index)) {
        int price = item->price * count;
        int money = g_Save.money;
        if (remaining)
            *remaining = money - price;
        if (money > 0)
            return money >= price;
    }
    return 0;
}
