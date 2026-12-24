#include "game/event_res.h"
#include "game/actor.h"

extern "C" {
void *CharaData_Find(void);
void CharaData_GetMotionPak(void *, int, int *, void *, void *, void *);
void MotionSet_SetPak(int, int, int);

void EventRes_AttachMotions(EventRes *eventRes, Actor *a)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (eventRes->motions[i].actorId == a->id) {
            int v;
            CharaData_GetMotionPak(CharaData_Find(), eventRes->motions[i].slot, &v, eventRes->motions[i].name, 0, 0);
            MotionSet_SetPak((int)a->motionSet, eventRes->motions[i].slot, v);
        }
    }
}
}
