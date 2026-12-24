#include "game/scroll_bar.h"

extern "C" void ScrollBar_ToEnd(ScrollBar *bar)
{
    bar->current.offset = bar->current.maxOffset;
}
