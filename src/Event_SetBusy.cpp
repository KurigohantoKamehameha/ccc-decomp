#include "game/event.h"

extern "C" void Event_SetBusy(Event *s)
{
    s->skip = 1;
}
