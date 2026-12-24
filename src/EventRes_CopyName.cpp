#include "game/event_file.h"
#include "game/event_res_funcs.h"
#include "game/libc_funcs.h"

int EventRes_CopyName(EventRes *eventRes, EventFile *eventFile, EventFile *eventFile2)
{
    int r0 = (int)memcpy(eventFile, eventFile2, 0x80);
    eventFile->deferred = eventFile2->deferred;
    eventFile->id = eventFile2->id;
    return r0;
}
