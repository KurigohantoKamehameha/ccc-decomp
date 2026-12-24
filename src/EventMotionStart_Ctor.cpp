#include "game/event_file.h"

extern "C" EventMotionStart *EventMotionStart_Ctor(EventMotionStart *p0)
{
    p0->actorId = -1;
    p0->slot = -1;
    p0->motionId = -1;
    p0->loop = 0;
    return p0;
}
