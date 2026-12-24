#include "game/dialog_box_funcs.h"
#include "game/dialog_globals.h"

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
