#include "game/scroll_bar.h"

extern "C" void ScrollBar_SetBarColor(ScrollBar *bar, int x)
{
    bar->current.barColor = x;
}
