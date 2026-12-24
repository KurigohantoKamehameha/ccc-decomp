#include "game/event.h"

extern "C" void Event_ClearBusy(Event *s)
{
    s->skip = 0;
}
