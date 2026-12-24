#include "game/scroll_bar.h"

extern "C" int ScrollBar_GetLayer(ScrollBar *bar)
{
    return bar->current.layer;
}
