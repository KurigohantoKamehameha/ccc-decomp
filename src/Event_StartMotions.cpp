#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/actor_funcs.h"

void Event_StartMotions(Event *event)
{
    if (EventRes_GetMotionStartCount(event->res) > 0) {
        for (int i = 0; i < EventRes_GetMotionStartCount(event->res); i++) {
            EventMotionStart *start = EventRes_GetMotionStart(event->res, i);
            if (start->actorId < 0)
                continue;
            Actor *actor = Actor_FindById(start->actorId);
            if (!actor)
                continue;
            Actor_PlayMotion(actor, start->slot, start->motionId, 0.0f);
        }
        EventRes_ClearMotionStarts(event->res);
    }
}
