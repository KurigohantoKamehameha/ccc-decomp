#include "game/dialog_box_funcs.h"

extern "C" int g_DialogTextLayer;

void DialogBox_SetTextLayer(int x, int arg1, int arg2, int arg3)
{
    g_DialogTextLayer = x;
}
