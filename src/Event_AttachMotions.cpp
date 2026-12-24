#include "game/event.h"

extern "C" void EventRes_AttachMotions(void *);

extern "C" void Event_AttachMotions(Event *s)
{
    EventRes_AttachMotions(s->res);
}
