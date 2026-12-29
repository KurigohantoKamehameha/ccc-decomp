#include "game/scroll_bar_funcs.h"

extern "C" {

void ScrollBar_Setup(ScrollBar *bar, float x, float y, float z, int b, int c)
{
    int r1 = ScrollBar_GetLayer(bar);
    int r2 = ScrollBar_GetPriority(bar);
    ScrollBar_SetupEx(bar, x, y, b, z, c, r1, r2);
}
}
