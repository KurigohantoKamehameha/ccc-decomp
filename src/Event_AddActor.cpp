#include "game/event.h"

extern "C" int EventRes_AddActor(int, int, int, int);
extern "C" int EventRes_LoadPendingMotions(int);

extern "C" int Event_AddActor(Event *p0, int p1, int p2)
{
    EventRes_AddActor(((int)p0->res), p1, p2, 0);
    int r1 = EventRes_LoadPendingMotions(((int)p0->res));
    return r1;
}
