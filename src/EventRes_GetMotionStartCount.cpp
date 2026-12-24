#include "game/event_res.h"

extern "C" int EventRes_GetMotionStartCount(EventRes *eventRes)
{
    return eventRes->motionStartCount;
}
