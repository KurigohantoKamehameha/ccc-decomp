#include "game/dialog_box_funcs.h"

extern "C" int g_DialogTextLayer;

void DialogBox_SetTextLayer(int x)
{
    g_DialogTextLayer = x;
}
