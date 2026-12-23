#include "game/funcs.h"
#include "game/protos.h"
typedef struct { char name[0x84]; int id; } Ent;
typedef struct { Ent a[15]; Ent b[15]; Ent c[15]; } O;
int EventRes_IsCharaId(O *, int);
void EventRes_ReleaseById(O *, int, int);
void EventRes_CopyName(O *, char *, char *);
void EventRes_ClearName(O *, char *);
void EventRes_ReplacePak(O *o, const char *name) {
    int i, k, m;
    int found = 0;
    for (i = 0; i < 15; i++) {
        if (o->b[i].id == 0) { found = 1; break; }
    }
    if (!found) {
        Event_RequestPak(o, name, 0, 0, 0);
        return;
    }
    for (k = 0; k < 15; k++) {
        if (o->b[k].id != -1 && EventRes_IsCharaId(o, o->b[k].id)) {
            if (o->b[k].id) EventRes_ReleaseById(o, o->b[k].id, 1);
            else EventRes_ReleaseById(o, o->b[k].id, 1);
            EventRes_CopyName(o, o->c[k].name, o->b[k].name);
            Event_ReleasePakById(o, o->b[k].id);
        }
    }
    Event_RequestPak(o, name, 0, 0, 0);
    for (m = 0; m < 15; m++) {
        if (o->c[m].id != -1) {
            if (EventRes_IsCharaId(o, o->c[m].id) && o->c[m].id) Event_RequestPak(o, o->c[m].name + 5, o->c[m].id, 0, 0);
            EventRes_ClearName(o, o->c[m].name);
        }
    }
}
