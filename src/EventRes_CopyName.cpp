#include "game/event_file.h"
struct EventRes;

extern "C" int memcpy(EventFile *, EventFile *, int);

extern "C" int EventRes_CopyName(EventRes *eventRes, EventFile *eventFile, EventFile *eventFile2)
{
    int r0 = memcpy(eventFile, eventFile2, 0x80);
    eventFile->deferred = eventFile2->deferred;
    eventFile->id = eventFile2->id;
    return r0;
}
