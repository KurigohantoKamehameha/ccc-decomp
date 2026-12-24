#include "game/funcs.h"
extern "C" int Shop_GetSoldOutFlag();

extern "C" void Shop_SetSoldOut(int arg0, int arg1)
{
    int result = Shop_GetSoldOutFlag();
    if (result < 0) {
        return;
    }
    Flag_Set(result, 1);
}
