#include "game/event_funcs.h"

void Event_SetCurrentBusy(void)
{
    void *p = (void *)Event_Get();
    if (p)
        Event_SetBusy((Event *)p);
}
