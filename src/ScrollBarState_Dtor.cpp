#include "game/mem_funcs.h"
#include "game/scroll_bar_state_funcs.h"

void ScrollBarState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
