#include "game/event_res.h"
#include "game/event_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/event_res_globals.h"

extern "C" {

void EventRes_ReleasePaks(EventRes *eventRes)
{
    char p1[256], p2[256];
    int i, j, k, m;
    for (i = 0; i < 15; i++)
        EventRes_ClearName(eventRes, (EventFile *)eventRes->files3[i].name);
    j = 0;
    for (k = 0; k < 15; k++) {
        if (strlen(eventRes->files2[k].name) && j < 15) {
            EventRes_CopyName(eventRes, (EventFile *)eventRes->files3[j].name, (EventFile *)eventRes->files2[k].name);
            j++;
        }
        if (strlen(eventRes->files[k].name) && j < 15) {
            EventRes_CopyName(eventRes, (EventFile *)eventRes->files3[j].name, (EventFile *)eventRes->files[k].name);
            j++;
        }
        if (j >= 15)
            break;
    }
    for (m = 0; m < 15; m++) {
        if (strlen(eventRes->files2[m].name)) {
            memset(p1, 0, 0xFF);
            sprintf(p1, D_089BD700, eventRes->files2[m].name);
            Pak_ReleaseByName((int)p1);
            Pak_Release((int)p1);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files2[m].name);
        }
        if (strlen(eventRes->files[m].name)) {
            memset(p2, 0, 0xFF);
            sprintf(p2, D_089BD700, eventRes->files[m].name);
            Pak_ReleaseByName((int)p2);
            Pak_Release((int)p2);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files[m].name);
        }
    }
}
}
