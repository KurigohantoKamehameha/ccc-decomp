#include "game/item_param.h"
#include "game/shop_funcs.h"

int Shop_CanSellItem(ItemParam *item)
{
    if (item == 0) {
        return 0;
    }
    return (0 < item->sellPrice);
}
