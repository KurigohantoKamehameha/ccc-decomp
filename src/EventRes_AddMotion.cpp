#include "game/event_res.h"
#include "game/event_file.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/actor_funcs.h"

extern "C" {
extern char D_089BD708[];
extern char D_089BD710[];
extern char D_089BD718[];
extern char D_089BD720[];
char *strstr(const char *, const char *);
int strcmp(const char *, const char *);
unsigned int strlen(const char *);
void *memcpy(void *, const void *, unsigned int);
int sprintf(char *, const char *, ...);
void CharaData_GetMotionPak(void *, int, int *, const char *, int, int);
void MotionSet_SetPak(void *, int, int);

int EventRes_AddMotion(EventRes *eventRes, const char *name, int arg)
{
    int idx, i, j, k, kind, found;
    Actor *a;
    if (eventRes->motionCount >= 15)
        return 0;
    idx = 0;
    for (k = 0; k < 15; k++) {
        if (eventRes->motions[k].actorId < 0)
            break;
        idx++;
    }
    a = Actor_FindByMotionPath(name);
    kind = -1;
    if (strstr(name, D_089BD708))
        kind = 5;
    else if (strstr(name, D_089BD710))
        kind = 6;
    else if (strstr(name, D_089BD718))
        kind = 7;
    if (kind < 0)
        return 1;
    if (a) {
        int t;
        eventRes->motions[idx].slot = kind;
        eventRes->motions[idx].actorId = a->id;
        eventRes->motions[idx].id = arg;
        CharaData_GetMotionPak(CharaData_Find(a->id), kind, &t, name, 0, 1);
        MotionSet_SetPak(a->motionSet, kind, t);
        sprintf(eventRes->motions[idx].name, D_089BD720, name);
        eventRes->motionCount++;
        return 1;
    }
    found = 0;
    for (j = 0; j < 15; j++) {
        if (strcmp(eventRes->pakNames[j].name, name) == 0) {
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 0; i < 15; i++) {
            if (!strlen(eventRes->pakNames[i].name)) {
                memcpy(eventRes->pakNames[i].name, name, 0x80);
                eventRes->pakNames[i].id = arg;
                break;
            }
        }
    }
    return 0;
}
}
