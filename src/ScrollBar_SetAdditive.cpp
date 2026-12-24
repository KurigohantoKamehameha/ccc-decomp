#include "game/scroll_bar.h"
struct S { char pad[0x30]; unsigned int v; };
extern "C" void ScrollBar_SetAdditive(ScrollBar *bar)
{
    bar->current.drawMode |= 0x100;
}
