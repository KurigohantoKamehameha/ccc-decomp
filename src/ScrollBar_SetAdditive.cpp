#include "game/scroll_bar.h"

extern "C" void ScrollBar_SetAdditive(ScrollBar *bar)
{
    bar->current.drawMode |= 0x100;
}
