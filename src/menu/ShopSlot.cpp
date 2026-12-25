#include "game/shop_slot.h"
#include "game/shop_slot_funcs.h"

ShopSlot *ShopSlot_Init(ShopSlot *slot)
{
    slot->money = 0;
    slot->category = -1;
    slot->id = -1;
    slot->count = 0;
    return slot;
}

void ShopSlot_Set(ShopSlot *slot, int money, int category, int id, int count)
{
    slot->money = money;
    slot->category = category;
    slot->id = id;
    slot->count = count;
}
