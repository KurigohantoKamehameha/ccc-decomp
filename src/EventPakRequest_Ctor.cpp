#include "game/event_file.h"

extern "C" EventFile *EventPakRequest_Ctor(EventFile *eventFile)
{
    eventFile->deferred = 0;
    eventFile->id = -1;
    return eventFile;
}
