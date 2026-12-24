#include "game/event_file.h"

extern "C" EventMotion *EventMotion_Ctor(EventMotion *eventMotion)
{
    eventMotion->slot = -1;
    eventMotion->actorId = -1;
    eventMotion->id = -1;
    return eventMotion;
}
