#include "game/save.h"
#include "game/shop_slot.h"

extern "C" {
int Inventory_Add(int, int, int);
int Var_AddClamp(int, int, int, int *);
int Money_Add(int, int);
int abs(int);
extern int D_7FFFFFFE;
}

extern "C" void Shop_ApplyTransaction(ShopSlot *slot)
{
    if (slot->category >= 0 && slot->id >= 0) {
        int change = slot->money - g_Save.money;
        Money_Add(change, g_Save.money);
        Inventory_Add(slot->category, slot->id, slot->count);
        Var_AddClamp(0x50, abs(change), 0, &D_7FFFFFFE);
        slot->category = -1;
        slot->id = -1;
        slot->count = 0;
        slot->money = 0;
    }
}
