#include "game/event_funcs.h"

void Event_ClearCurrentBusy(void)
{
    void *p = (void *)Event_Get();
    if (p)
        Event_ClearBusy((Event *)p);
}
