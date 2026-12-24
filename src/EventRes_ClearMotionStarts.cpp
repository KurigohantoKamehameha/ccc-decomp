#include "game/event_res.h"
#include "game/event_res_funcs.h"

extern "C" {
struct Link {
    int actorId, slot, motionId;
    char loop;

    Link()
    {
        actorId = -1;
        slot = -1;
        motionId = -1;
        loop = 0;
    }
};

void EventRes_ClearMotionStarts(EventRes *eventRes)
{
    for (int i = 0; i < eventRes->motionStartCount; i++)
        ((Link *)&eventRes->motionStarts)[i] = Link();
    eventRes->motionStartCount = 0;
}
}
