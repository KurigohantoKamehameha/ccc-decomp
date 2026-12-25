#include "game/event.h"
#include "game/event_funcs.h"

extern "C" int EventRes_RequestPaks(int);

void Event_StartLoad(Event *p0)
{
    EventRes_RequestPaks(((int)p0->res));
    p0->state = 0x1;
}
