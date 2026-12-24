#include "game/funcs.h"

extern "C" {
typedef unsigned int undefined4;
typedef unsigned int uint;

undefined4 Table_NewRowOrFail(int *param_1, uint param_2, int param_3)
{
    int new_var;
    void *pvVar1;
    if ((((*param_1) == 0) || (((uint)param_1[1]) <= param_2)) ||
        ((pvVar1 = Mem_NewArray(param_3 << 2), pvVar1 == ((void *)0x0)))) {
        return 0;
    }
    *((void **)((*param_1) + (param_2 * 8))) = pvVar1;
    new_var = param_2 * 8;
    *((int *)(((*param_1) + new_var) + 4)) = param_3;
    return 1;
}
}
