#include "game/shop_slot.h"

extern "C" ShopSlot *ShopSlot_Init(ShopSlot *slot)
{
    slot->money = 0;
    slot->category = -1;
    slot->id = -1;
    slot->count = 0;
    return slot;
}
