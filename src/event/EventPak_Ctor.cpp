#include "game/event_file.h"
#include "game/event_pak_funcs.h"

EventHandle *EventPak_Ctor(EventHandle *eventHandle)
{
    eventHandle->handle = 0;
    eventHandle->id = -1;
    return eventHandle;
}
