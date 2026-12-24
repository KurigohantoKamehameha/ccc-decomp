#include "game/event_file.h"

extern "C" EventMotion *EventMotion_Ctor(EventMotion *p0)
{
    p0->slot = -1;
    p0->actorId = -1;
    p0->id = -1;
    return p0;
}
