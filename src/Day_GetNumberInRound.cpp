#include "game/day_funcs.h"
#include "game/save.h"

extern "C" {

int Day_GetNumberInRound(int arg0)
{
    int var_a0;
    int var_a1;
    var_a0 = arg0;
    var_a1 = var_a0 < 0xA;
    if (var_a0 == (-1)) {
        var_a0 = *((int *)(((signed char *)(&g_Save)) + 0x68));
        ;
    }
    if ((var_a0 < 0xA) == 0) {
        return Day_GetIndexInRound(var_a0) + 1;
    }
    return 0;
}
}
