#include "game/scroll_bar.h"

extern "C" void ScrollBar_SetLayer(ScrollBar *bar, int layer)
{
    bar->current.layer = layer;
}
