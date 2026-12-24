#include "game/scroll_bar.h"
#include "game/scroll_bar_funcs.h"

void ScrollBar_ToEnd(ScrollBar *bar)
{
    bar->current.offset = bar->current.maxOffset;
}
