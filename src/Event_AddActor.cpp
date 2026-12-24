#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"

void Event_AddActor(Event *p0, int p1, int p2)
{
    EventRes_AddActor(p0->res, p1, p2, 0);
    EventRes_LoadPendingMotions(p0->res);
}
