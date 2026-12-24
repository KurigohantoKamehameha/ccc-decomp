#include "game/event_res.h"


typedef struct A { char pad[0x14]; int f14; char p2[0x8DC - 0x18]; int f8DC; } A;
void *CharaData_Find(void);
void CharaData_GetMotionPak(void *, int, int *, void *, void *, void *);
void MotionSet_SetPak(int, int, int);
void EventRes_AttachMotions(EventRes *o, A *a)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (o->motions[i].actorId == a->f14) {
            int v;
            CharaData_GetMotionPak(CharaData_Find(), o->motions[i].slot, &v, o->motions[i].name, 0, 0);
            MotionSet_SetPak(a->f8DC, o->motions[i].slot, v);
        }
    }
}
