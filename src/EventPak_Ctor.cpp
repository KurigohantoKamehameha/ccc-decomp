#include "game/event_file.h"

extern "C" EventHandle *EventPak_Ctor(EventHandle *eventHandle)
{
    eventHandle->handle = 0;
    eventHandle->id = -1;
    return eventHandle;
}
