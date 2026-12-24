#include "game/scroll_bar.h"

extern "C" void ScrollBar_ToTop(ScrollBar *bar)
{
    bar->current.offset = 0.0f;
}
