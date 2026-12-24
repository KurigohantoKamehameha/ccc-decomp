#include "game/funcs.h"
#include "game/protos.h"
#include "game/event_res.h"

extern "C" {
int EventRes_IsCharaId(EventRes *, int);
void EventRes_ReleaseById(EventRes *, int, int);
void EventRes_CopyName(EventRes *, char *, char *);
void EventRes_ClearName(EventRes *, char *);

void EventRes_ReplacePak(EventRes *o, const char *name)
{
    int i, k, m;
    int found = 0;
    for (i = 0; i < 15; i++) {
        if (o->files2[i].id == 0) {
            found = 1;
            break;
        }
    }
    if (!found) {
        EventRes_RequestPak(o, (void *)name, 0, 0, 0);
        return;
    }
    for (k = 0; k < 15; k++) {
        if (o->files2[k].id != -1 && EventRes_IsCharaId(o, o->files2[k].id)) {
            if (o->files2[k].id)
                EventRes_ReleaseById(o, o->files2[k].id, 1);
            else
                EventRes_ReleaseById(o, o->files2[k].id, 1);
            EventRes_CopyName(o, o->files3[k].name, o->files2[k].name);
            EventRes_ReleasePakById(o, o->files2[k].id);
        }
    }
    EventRes_RequestPak(o, (void *)name, 0, 0, 0);
    for (m = 0; m < 15; m++) {
        if (o->files3[m].id != -1) {
            if (EventRes_IsCharaId(o, o->files3[m].id) && o->files3[m].id)
                EventRes_RequestPak(o, o->files3[m].name + 5, o->files3[m].id, 0, 0);
            EventRes_ClearName(o, o->files3[m].name);
        }
    }
}
}
