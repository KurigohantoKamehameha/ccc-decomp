#include "game/scroll_bar.h"

extern "C" int ScrollBar_GetPriority(ScrollBar *bar)
{
    return bar->current.priority;
}
