#include "game/funcs.h"
extern "C" int Shop_GetSoldOutFlag();

extern "C" void Shop_SetSoldOut(void)
{
    int result = Shop_GetSoldOutFlag();
    if (result < 0) {
        return;
    }
    Flag_Set(result, 1);
}
