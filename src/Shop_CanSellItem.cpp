#include "game/item_param.h"

extern "C" int Shop_CanSellItem(ItemParam *item)
{
    if (item == 0) {
        return 0;
    }
    return (0 < item->sellPrice);
}
