#include "game/event_file.h"
#include "game/event_motion_funcs.h"

EventMotion *EventMotion_Ctor(EventMotion *eventMotion)
{
    eventMotion->slot = -1;
    eventMotion->actorId = -1;
    eventMotion->id = -1;
    return eventMotion;
}
