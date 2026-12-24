#include "game/funcs.h"
extern "C" int Shop_GetSoldOutFlag();

extern "C" int Shop_IsSoldOut(int arg0, int arg1)
{
    int r0 = Shop_GetSoldOutFlag();
    if (r0 < 0) {
        return 0;
    }
    int r1 = Flag_Get(r0);
    if (r1 == 0) {
        return 0;
    }
    return 1;
}
