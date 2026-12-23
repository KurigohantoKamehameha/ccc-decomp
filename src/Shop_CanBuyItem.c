#include "game/save.h"
typedef struct { int type, index; char pad[0x54]; int price; } Item;

extern int Shop_IsSoldOut(int, int);
extern int Inventory_GetFreeSpace(int, int);
int Shop_CanBuyItem(Item *item, int count, int *remaining)
{
    if (item && !Shop_IsSoldOut(item->type, item->index) && Inventory_GetFreeSpace(item->type, item->index) > 0) {
        int price = item->price * count;
        int money = g_Save.money;
        if (remaining)
            *remaining = money - price;
        if (money > 0)
            return money >= price;
    }
    return 0;
}
