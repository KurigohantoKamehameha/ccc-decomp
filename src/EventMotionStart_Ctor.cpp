#include "game/event_file.h"

extern "C" EventMotionStart *EventMotionStart_Ctor(EventMotionStart *eventMotionStart)
{
    eventMotionStart->actorId = -1;
    eventMotionStart->slot = -1;
    eventMotionStart->motionId = -1;
    eventMotionStart->loop = 0;
    return eventMotionStart;
}
