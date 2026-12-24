#include "game/event_res.h"
#include "game/event_res_funcs.h"

void EventRes_DisableActors(EventRes *eventRes)
{
    eventRes->ready = 0;
}
