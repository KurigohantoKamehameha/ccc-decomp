#include "game/event_file.h"

extern "C" EventFile *EventPakRequest_Ctor(EventFile *p0)
{
    p0->deferred = 0;
    p0->id = -1;
    return p0;
}
