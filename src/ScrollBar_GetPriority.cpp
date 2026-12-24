#include "game/scroll_bar.h"
#include "game/scroll_bar_funcs.h"

int ScrollBar_GetPriority(ScrollBar *bar)
{
    return bar->current.priority;
}
