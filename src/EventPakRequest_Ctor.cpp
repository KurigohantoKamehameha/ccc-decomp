#include "game/event_file.h"
#include "game/event_pak_request_funcs.h"

EventFile *EventPakRequest_Ctor(EventFile *eventFile)
{
    eventFile->deferred = 0;
    eventFile->id = -1;
    return eventFile;
}
