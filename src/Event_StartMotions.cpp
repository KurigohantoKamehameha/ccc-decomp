#include "game/event.h"
#include "game/event_file.h"
#include "game/actor_funcs.h"

extern "C" {
int EventRes_GetMotionStartCount(void *);
EventMotionStart *EventRes_GetMotionStart(void *, int);
void EventRes_ClearMotionStarts(void *);

void Event_StartMotions(Event *x)
{
    int i;
    if (EventRes_GetMotionStartCount(x->res) > 0) {
        for (i = 0; i < EventRes_GetMotionStartCount(x->res); i++) {
            EventMotionStart *e = EventRes_GetMotionStart(x->res, i);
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
