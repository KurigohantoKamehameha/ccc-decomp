#include "game/funcs.h"
#include "game/protos.h"
#include "game/event_res.h"

extern "C" {
int EventRes_IsCharaId(EventRes *, int);
void EventRes_ReleaseById(EventRes *, int, int);
void EventRes_CopyName(EventRes *, char *, char *);
void EventRes_ClearName(EventRes *, char *);

void EventRes_ReplacePak(EventRes *eventRes, const char *name)
{
    int i, k, m;
    int found = 0;
    for (i = 0; i < 15; i++) {
        if (eventRes->files2[i].id == 0) {
            found = 1;
            break;
        }
    }
    if (!found) {
        EventRes_RequestPak(eventRes, (void *)name, 0, 0, 0);
        return;
    }
    for (k = 0; k < 15; k++) {
        if (eventRes->files2[k].id != -1 && EventRes_IsCharaId(eventRes, eventRes->files2[k].id)) {
            if (eventRes->files2[k].id)
                EventRes_ReleaseById(eventRes, eventRes->files2[k].id, 1);
            else
                EventRes_ReleaseById(eventRes, eventRes->files2[k].id, 1);
            EventRes_CopyName(eventRes, eventRes->files3[k].name, eventRes->files2[k].name);
            EventRes_ReleasePakById(eventRes, eventRes->files2[k].id);
        }
    }
    EventRes_RequestPak(eventRes, (void *)name, 0, 0, 0);
    for (m = 0; m < 15; m++) {
        if (eventRes->files3[m].id != -1) {
            if (EventRes_IsCharaId(eventRes, eventRes->files3[m].id) && eventRes->files3[m].id)
                EventRes_RequestPak(eventRes, eventRes->files3[m].name + 5, eventRes->files3[m].id, 0, 0);
            EventRes_ClearName(eventRes, eventRes->files3[m].name);
        }
    }
}
}
