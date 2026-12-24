#include "game/save.h"
#include "game/shop_slot.h"
#include "game/inventory_funcs.h"
#include "game/libc_funcs.h"
#include "game/money_funcs.h"
#include "game/shop_funcs.h"
#include "game/var_funcs.h"

extern "C" {
extern int D_7FFFFFFE;
}

void Shop_ApplyTransaction(ShopSlot *slot)
{
    if (slot->category >= 0 && slot->id >= 0) {
        int change = slot->money - g_Save.money;
        Money_Add(change);
        Inventory_Add(slot->category, slot->id, slot->count);
        Var_AddClamp(0x50, abs(change), 0, (int)&D_7FFFFFFE);
        slot->category = -1;
        slot->id = -1;
        slot->count = 0;
        slot->money = 0;
    }
}
