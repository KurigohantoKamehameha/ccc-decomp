#include "game/event_res.h"
#include "game/actor.h"

extern "C" {
void *CharaData_Find(void);
void CharaData_GetMotionPak(void *, int, int *, void *, void *, void *);
void MotionSet_SetPak(int, int, int);

void EventRes_AttachMotions(EventRes *o, Actor *a)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (o->motions[i].actorId == a->id) {
            int v;
            CharaData_GetMotionPak(CharaData_Find(), o->motions[i].slot, &v, o->motions[i].name, 0, 0);
            MotionSet_SetPak((int)a->motionSet, o->motions[i].slot, v);
        }
    }
}
}
