#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"

void Event_AttachMotions(Event *s, Actor *actor)
{
    EventRes_AttachMotions(s->res, actor);
}
