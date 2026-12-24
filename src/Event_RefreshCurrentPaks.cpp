#include "game/event_funcs.h"

void Event_RefreshCurrentPaks(int a)
{
    void *p = (void *)Event_Get();
    if (p)
        Event_RefreshPaks((Event *)p, a);
}
