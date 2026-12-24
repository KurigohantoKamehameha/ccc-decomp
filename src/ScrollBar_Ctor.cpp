#include "game/scroll_bar.h"
#include "game/scroll_bar_funcs.h"
#include "game/scroll_bar_state_funcs.h"

void *ScrollBar_Ctor(ScrollBar *bar)
{
    ScrollBarState_Init((ScrollBarState *)bar);
    ScrollBarState_Init((ScrollBarState *)(ScrollBar *)((char *)&bar->saved));
    bar->hasSaved = 0;
    return bar;
}
