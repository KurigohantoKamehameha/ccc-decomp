#include "game/event_file.h"
struct EventRes;
extern "C" int memset(EventFile *, int, int);

extern "C" int EventRes_ClearName(EventRes *eventRes, EventFile *eventFile)
{
    int r0 = memset(eventFile, 0, 0x80);
    eventFile->id = -1;
    eventFile->deferred = 0;
    return r0;
}
