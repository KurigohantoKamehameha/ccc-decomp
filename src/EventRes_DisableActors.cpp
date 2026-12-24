#include "game/event_res.h"

extern "C" void EventRes_DisableActors(EventRes *eventRes)
{
    eventRes->ready = 0;
}
