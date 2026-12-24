#include "game/dialog_box_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/layout_funcs.h"
#include "game/dialog_globals.h"

extern "C" {

void DialogBox_SetFrameLayer(int param_1)
{
    int iVar1;
    g_DialogWindowLayer = param_1;
    if (param_1 <= (1 - 1)) {
        iVar1 = (int)LayoutRes_Get(0x34, 0);
        if (iVar1 != 0) {
            *((unsigned int *)(iVar1 + 0xd0)) = 0;
        }
        iVar1 = (int)LayoutRes_Get(0x35, 0);
        if (iVar1 != 0) {
            *((unsigned int *)(iVar1 + 0xd0)) = 0;
        }
    } else {
        iVar1 = (int)LayoutRes_Get(0x34, 1);
        if (iVar1 != 0) {
            *((int *)(iVar1 + 0xd0)) = param_1;
        }
        iVar1 = (int)LayoutRes_Get(0x35, 1);
        if (iVar1 != 0) {
            *((int *)(iVar1 + 0xd0)) = param_1;
        }
    }
    return;
}
}
