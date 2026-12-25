#include "game/event_file.h"
#include "game/event_motion_start_funcs.h"

EventMotionStart *EventMotionStart_Ctor(EventMotionStart *eventMotionStart)
{
    eventMotionStart->actorId = -1;
    eventMotionStart->slot = -1;
    eventMotionStart->motionId = -1;
    eventMotionStart->loop = 0;
    return eventMotionStart;
}
