#include "game/scroll_bar.h"

extern "C" int ScrollBarState_Init(ScrollBar *);

extern "C" void *ScrollBar_Ctor(ScrollBar *bar)
{
    ScrollBarState_Init(bar);
    ScrollBarState_Init((ScrollBar *)((char *)&bar->saved));
    bar->hasSaved = 0;
    return bar;
}
