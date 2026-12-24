#include "game/funcs.h"

extern "C" {
typedef unsigned int undefined4;
extern int g_NamePlateLayer;

void NamePlate_SetLayer(int param_1)
{
    int iVar1;
    g_NamePlateLayer = param_1;
    if (param_1 <= (1 - 1)) {
        iVar1 = LayoutRes_Get(0x20, 1);
        *((undefined4 *)(iVar1 + 0xd0)) = 0;
        iVar1 = LayoutRes_Get(0x23, 0);
        if (iVar1 != 0) {
            *((undefined4 *)(iVar1 + 0xd0)) = 0;
        }
    } else {
        iVar1 = LayoutRes_Get(0x20, 1);
        *((int *)(iVar1 + 0xd0)) = param_1;
        iVar1 = LayoutRes_Get(0x23, 1);
        if (iVar1 != 0) {
            *((int *)(iVar1 + 0xd0)) = param_1;
        }
    }
    return;
}
}
