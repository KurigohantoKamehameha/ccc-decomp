#include "game/scroll_bar.h"
#include "game/scroll_bar_funcs.h"

void ScrollBar_ToTop(ScrollBar *bar)
{
    bar->current.offset = 0.0f;
}
