#include "game/funcs.h"

extern "C" {
typedef unsigned int undefined4;
undefined4 BgField_CheckWalkable(float param_1, void *param_2, float *param_3);

undefined4 BgField_CheckCurrentWalkable(float *param_1)
{
    void *pvVar1;
    double new_var3;
    void *new_var2;
    undefined4 uVar2;
    pvVar1 = (new_var2 = (void *)BgField_Get());
    new_var3 = 4.0;
    if (pvVar1 == ((void *)0x0)) {
        do {
        } while (0);
        return 0xffffffff;
    }
    uVar2 = new_var3;
    uVar2 = BgField_CheckWalkable(uVar2, pvVar1, param_1);
    return uVar2;
}
}
