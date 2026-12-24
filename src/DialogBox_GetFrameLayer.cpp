#include "game/dialog_box_funcs.h"

extern "C" int g_DialogWindowLayer;

int DialogBox_GetFrameLayer(int arg0, int arg1, int arg2, int arg3)
{
    int ret;
    if (g_DialogWindowLayer >= 0) {
        ret = g_DialogWindowLayer;
    } else {
        ret = 0x0;
    }
    return ret;
}
