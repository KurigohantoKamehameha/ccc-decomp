#include "game/event_file.h"
#include "game/event_cam_bank_funcs.h"

EventHandle *EventCamBank_Ctor(EventHandle *eventHandle)
{
    eventHandle->handle = 0;
    eventHandle->id = -1;
    return eventHandle;
}
