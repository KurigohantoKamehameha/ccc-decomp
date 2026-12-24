#include "game/scroll_bar.h"
#include "game/scroll_bar_funcs.h"

void ScrollBar_SetBarColor(ScrollBar *bar, int barColor)
{
    bar->current.barColor = barColor;
}
