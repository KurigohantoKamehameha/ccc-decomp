extern "C" {
#include "game/save.h"
#include "game/day_funcs.h"
#include "game/item_funcs.h"
#include "game/libc_funcs.h"
}
extern "C" const int g_RoundTriggerItems[7][2];

static inline int RestrictIndex(const int &value, const int &low, const int &high)
{
    int result;
    if (value < low) {
        result = low;
    } else if (value > high) {
        result = high;
    } else {
        result = value;
    }
    return result;
}

int Item_HasRoundItem(int itemSlot)
{
    int packedItems[7][2];
    memcpy(packedItems, g_RoundTriggerItems, sizeof(packedItems));

    const int low = 0;
    int chapter = RestrictIndex(Day_GetRound() - 1, low, 6);
    int slot = RestrictIndex(itemSlot, low, 1);
    int packedId = packedItems[chapter][slot];
    InvSlot *entry = (InvSlot *)(Item_GetInv(packedId >> 16, (unsigned short)packedId));
    if (entry && entry->count) {
        return 1;
    }
    return 0;
}
