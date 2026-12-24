#include "game/event_res.h"
#include "game/event_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/event_res_globals.h"

extern "C" {

void EventRes_ReleasePakById(EventRes *eventRes, int id)
{
    char p1[256], p2[256];
    int i;
    for (i = 0; i < 15; i++) {
        if (strlen(eventRes->files2[i].name)) {
            if (eventRes->files2[i].id != id)
                continue;
            memset(p1, 0, 0xFF);
            sprintf(p1, D_089BD700, eventRes->files2[i].name);
            Pak_ReleaseByName((int)p1);
            Pak_Release((int)p1);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files2[i].name);
        }
        if (strlen(eventRes->files[i].name)) {
            if (eventRes->files[i].id != id)
                continue;
            memset(p2, 0, 0xFF);
            sprintf(p2, D_089BD700, eventRes->files[i].name);
            Pak_ReleaseByName((int)p2);
            Pak_Release((int)p2);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files[i].name);
        }
    }
}
}
