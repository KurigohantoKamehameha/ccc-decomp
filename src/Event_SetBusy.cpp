#include "game/event.h"
#include "game/event_funcs.h"

void Event_SetBusy(Event *s)
{
    s->skip = 1;
}
