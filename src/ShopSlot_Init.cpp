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
