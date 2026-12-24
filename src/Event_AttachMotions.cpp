#include "game/event.h"
struct Actor;

extern "C" void EventRes_AttachMotions(void *);

extern "C" void Event_AttachMotions(Event *s, Actor *actor)
{
    EventRes_AttachMotions(s->res);
}
