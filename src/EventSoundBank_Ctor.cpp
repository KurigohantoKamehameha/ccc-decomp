#include "game/event_file.h"

extern "C" EventHandle *EventSoundBank_Ctor(EventHandle *eventHandle)
{
    eventHandle->handle = -1;
    eventHandle->id = -1;
    return eventHandle;
}
