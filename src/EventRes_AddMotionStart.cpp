#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"

void EventRes_AddMotionStart(EventRes *res, int actorId, int slot, int motionId, unsigned char loop)
{
    int n = res->motionStartCount;
    if (n < 15) {
        res->motionStarts[n].actorId = actorId;
        res->motionStarts[n].slot = slot;
        res->motionStarts[n].motionId = motionId;
        res->motionStarts[n].loop = loop;
        res->motionStartCount = n + 1;
    }
}
