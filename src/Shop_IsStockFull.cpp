#include "game/inventory_funcs.h"
#include "game/shop_funcs.h"

int Shop_IsStockFull(int arg0, int arg1)
{
    int result = Inventory_GetFreeSpace(arg0, arg1);
    if (result > 0) {
        return 0;
    }
    return 1;
}
