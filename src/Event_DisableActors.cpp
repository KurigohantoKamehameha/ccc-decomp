#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"

void Event_DisableActors(Event *s)
{
    EventRes_DisableActors(s->res);
}
