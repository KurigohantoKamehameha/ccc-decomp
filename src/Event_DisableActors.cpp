#include "game/event.h"

extern "C" void EventRes_DisableActors(void *);

extern "C" void Event_DisableActors(Event *s)
{
    EventRes_DisableActors(s->res);
}
