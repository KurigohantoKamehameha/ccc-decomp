#include "game/scroll_bar.h"
#include "game/scroll_bar_funcs.h"

void ScrollBar_SetAdditive(ScrollBar *bar)
{
    bar->current.drawMode |= 0x100;
}
