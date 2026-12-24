#include "game/event_file.h"
#include "game/event_res_funcs.h"
#include "game/libc_funcs.h"

int EventRes_ClearName(EventRes *eventRes, EventFile *eventFile)
{
    int r0 = (int)memset(eventFile, 0, 0x80);
    eventFile->id = -1;
    eventFile->deferred = 0;
    return r0;
}
