#include "game/event_res.h"
#include "game/event_file.h"
#include "game/event_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
void EventRes_RequestPaks(EventRes *eventRes)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (strlen(eventRes->files3[i].name)) {
            EventRes_CopyName(eventRes, &eventRes->files[i], (EventFile *)eventRes->files3[i].name);
            Pak_Request((const char *)&eventRes->files[i], 0, -1, 0, 0);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files3[i].name);
        }
    }
}
}
