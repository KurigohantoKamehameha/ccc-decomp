#include "game/event.h"
#include "game/event_funcs.h"

extern "C" int EventRes_RequestPaks(int);

int Event_StartLoad(Event *p0)
{
    int r0 = EventRes_RequestPaks(((int)p0->res));
    p0->state = 0x1;
    return r0;
}
