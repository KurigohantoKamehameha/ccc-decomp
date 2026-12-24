#include "game/event.h"
#include "game/event_funcs.h"

void Event_SetKeepActorsVisible(Event *s, unsigned char x)
{
    s->keepActorsVisible = x;
}
