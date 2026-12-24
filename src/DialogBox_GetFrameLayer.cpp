#include "game/dialog_box_funcs.h"
#include "game/dialog_globals.h"

int DialogBox_GetFrameLayer(void)
{
    int ret;
    if (g_DialogWindowLayer >= 0) {
        ret = g_DialogWindowLayer;
    } else {
        ret = 0x0;
    }
    return ret;
}
