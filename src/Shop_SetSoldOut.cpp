#include "game/flag_funcs.h"
#include "game/shop_funcs.h"

void Shop_SetSoldOut(int arg0, int arg1)
{
    int result = Shop_GetSoldOutFlag(arg0, arg1);
    if (result < 0) {
        return;
    }
    Flag_Set(result, 1);
}
