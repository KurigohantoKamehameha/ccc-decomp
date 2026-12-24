#include "game/flag_funcs.h"
#include "game/shop_funcs.h"

int Shop_IsSoldOut(int arg0, int arg1)
{
    int r0 = Shop_GetSoldOutFlag(arg0, arg1);
    if (r0 < 0) {
        return 0;
    }
    int r1 = Flag_Get(r0);
    if (r1 == 0) {
        return 0;
    }
    return 1;
}
