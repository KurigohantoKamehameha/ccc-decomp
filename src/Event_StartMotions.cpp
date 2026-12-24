#include "game/event.h"
#include "game/event_file.h"
#include "game/actor_funcs.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"

extern "C" {
void Event_StartMotions(Event *x)
{
    int i;
    if (EventRes_GetMotionStartCount(x->res) > 0) {
        for (i = 0; i < EventRes_GetMotionStartCount(x->res); i++) {
            EventMotionStart *e = (EventMotionStart *)EventRes_GetMotionStart((int)x->res, i);
            int h;
            if (e->actorId < 0)
                continue;
            h = (int)Actor_FindById(e->actorId);
            if (h == 0)
                continue;
            Actor_PlayMotion((Actor *)h, e->slot, e->motionId, 0.0f);
        }
        EventRes_ClearMotionStarts(x->res);
    }
}
}
