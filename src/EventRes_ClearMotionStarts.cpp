#include "game/event_res.h"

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

void EventRes_ClearMotionStarts(EventRes *p)
{
    for (int i = 0; i < p->motionStartCount; i++)
        ((Link *)&p->motionStarts)[i] = Link();
    p->motionStartCount = 0;
}
}
