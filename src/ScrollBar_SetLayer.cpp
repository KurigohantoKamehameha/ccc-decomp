#include "game/scroll_bar.h"
#include "game/scroll_bar_funcs.h"

void ScrollBar_SetLayer(ScrollBar *bar, int layer)
{
    bar->current.layer = layer;
}
