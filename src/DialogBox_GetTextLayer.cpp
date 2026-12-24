#include "game/dialog_box_funcs.h"

extern "C" int g_DialogTextLayer;

int DialogBox_GetTextLayer(void)
{
    int ret;
    if (g_DialogTextLayer >= 0) {
        ret = g_DialogTextLayer;
    } else {
        ret = 0x0;
    }
    return ret;
}
