#include "game/shop_slot.h"

extern "C" void ShopSlot_Set(ShopSlot *slot, int money, int category, int id, int count)
{
    slot->money = money;
    slot->category = category;
    slot->id = id;
    slot->count = count;
}
