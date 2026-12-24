#include "game/scroll_bar.h"
#include "game/scroll_bar_funcs.h"

void ScrollBar_SetPriority(ScrollBar *bar, int priority)
{
    bar->current.priority = priority;
}
