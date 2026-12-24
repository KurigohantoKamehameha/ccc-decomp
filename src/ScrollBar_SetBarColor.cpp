#include "game/scroll_bar.h"

extern "C" void ScrollBar_SetBarColor(ScrollBar *bar, int barColor)
{
    bar->current.barColor = barColor;
}
