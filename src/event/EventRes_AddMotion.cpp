#include "game/addr.h"
#include "game/event_res.h"
#include "game/event_file.h"
#include "game/actor_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/libc_funcs.h"
#include "game/event_res_globals.h"

extern "C" {
void *CharaData_Find(int);
void CharaData_GetMotionPak(void *, int, int *, const char *, int, int);

int EventRes_AddMotion(EventRes *eventRes, const char *name, int arg)
{
    int idx, i, j, k, kind, found;
    Actor *actor;
    if (eventRes->motionCount >= 15)
        return 0;
    idx = 0;
    for (k = 0; k < 15; k++) {
        if (eventRes->motions[k].actorId < 0)
            break;
        idx++;
    }
    actor = Actor_FindByMotionPath(name);
    kind = -1;
    if (strstr(name, "0006"))
        kind = 5;
    else if (strstr(name, "0007"))
        kind = 6;
    else if (strstr(name, "0008"))
        kind = 7;
    if (kind < 0)
        return 1;
    if (actor) {
        int t;
        eventRes->motions[idx].slot = kind;
        eventRes->motions[idx].actorId = actor->id;
        eventRes->motions[idx].id = arg;
        CharaData_GetMotionPak(CharaData_Find(actor->id), kind, &t, name, 0, 1);
        MotionSet_SetPak(actor->motionSet, kind, t);
        sprintf(eventRes->motions[idx].name, "%s", name);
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
