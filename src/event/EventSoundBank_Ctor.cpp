#include "game/event_file.h"
#include "game/event_sound_bank_funcs.h"

EventHandle *EventSoundBank_Ctor(EventHandle *eventHandle)
{
    eventHandle->handle = -1;
    eventHandle->id = -1;
    return eventHandle;
}
