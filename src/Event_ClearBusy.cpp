#include "game/event.h"
#include "game/event_funcs.h"

void Event_ClearBusy(Event *s)
{
    s->skip = 0;
}
