#include "game/event_ui_state_funcs.h"
#include "game/mem_funcs.h"

void EventUIState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
