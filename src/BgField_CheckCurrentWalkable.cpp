#include "game/bg_field_funcs.h"

extern "C" {
unsigned int BgField_CheckCurrentWalkable(const void *param_1)
{
    void *pvVar1;
    double new_var3;
    void *new_var2;
    unsigned int uVar2;
    pvVar1 = (new_var2 = (void *)BgField_Get());
    new_var3 = 4.0;
    if (pvVar1 == (void *)0x0) {
        do {
        } while (0);
        return 0xffffffff;
    }
    uVar2 = new_var3;
    uVar2 = BgField_CheckWalkable((BgField *)pvVar1, (Vec3 *)((float *)param_1), uVar2);
    return uVar2;
}
}
