#include "game/event.h"
#include "game/event_funcs.h"

int Event_IsNotLoading(Event *p0)
{
    return ((p0->state ^ 0x2) != 0);
}
