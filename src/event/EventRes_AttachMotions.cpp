#include "game/chara_data_funcs.h"
#include "game/event_res.h"
#include "game/actor.h"
#include "game/event_res_funcs.h"
#include "game/motion_set_funcs.h"

extern "C" {

void EventRes_AttachMotions(EventRes *eventRes, Actor *actor)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (eventRes->motions[i].actorId == actor->id) {
            int v;
            CharaData_GetMotionPak(CharaData_Find(eventRes->motions[i].actorId), eventRes->motions[i].slot, &v,
                (int)eventRes->motions[i].name, 0, 0);
            MotionSet_SetPak(actor->motionSet, eventRes->motions[i].slot, v);
        }
    }
}
}
