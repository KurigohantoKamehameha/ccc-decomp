#include "game/scroll_bar.h"

extern "C" void ScrollBar_SetLayer(ScrollBar *bar, int x)
{
    bar->current.layer = x;
}
