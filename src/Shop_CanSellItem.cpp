#include "game/item_param.h"

extern "C" int Shop_CanSellItem(ItemParam *p0)
{
    if (p0 == 0) {
        return 0;
    }
    return (0 < p0->sellPrice);
}
