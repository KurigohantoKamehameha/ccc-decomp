#include "game/event_res.h"

extern "C" int EventRes_GetMotionStartCount(EventRes *s)
{
    return s->motionStartCount;
}
