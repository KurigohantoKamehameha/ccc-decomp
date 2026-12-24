#include "game/scroll_bar.h"

extern "C" void ScrollBar_SetPriority(ScrollBar *bar, int x)
{
    bar->current.priority = x;
}
