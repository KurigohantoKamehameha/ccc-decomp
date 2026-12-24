#include "game/event_file.h"

extern "C" EventHandle *EventSoundBank_Ctor(EventHandle *p0)
{
    p0->handle = -1;
    p0->id = -1;
    return p0;
}
