#include "game/scroll_bar.h"

extern "C" void ScrollBar_SetPriority(ScrollBar *bar, int priority)
{
    bar->current.priority = priority;
}
