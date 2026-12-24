#include "game/event_res.h"

extern "C" void EventRes_DisableActors(EventRes *s)
{
    s->ready = 0;
}
