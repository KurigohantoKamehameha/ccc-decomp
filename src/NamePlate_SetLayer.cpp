#include "game/layout_res_funcs.h"
#include "game/name_plate_funcs.h"
#include "game/layout_funcs.h"
#include "game/name_plate_globals.h"

extern "C" {

void NamePlate_SetLayer(int param_1)
{
    int iVar1;
    g_NamePlateLayer = param_1;
    if (param_1 <= (1 - 1)) {
        iVar1 = (int)LayoutRes_Get(0x20, 1);
        *((unsigned int *)(iVar1 + 0xd0)) = 0;
        iVar1 = (int)LayoutRes_Get(0x23, 0);
        if (iVar1 != 0) {
            *((unsigned int *)(iVar1 + 0xd0)) = 0;
        }
    } else {
        iVar1 = (int)LayoutRes_Get(0x20, 1);
        *((int *)(iVar1 + 0xd0)) = param_1;
        iVar1 = (int)LayoutRes_Get(0x23, 1);
        if (iVar1 != 0) {
            *((int *)(iVar1 + 0xd0)) = param_1;
        }
    }
    return;
}
}
