#include "game/event_file.h"

extern "C" EventHandle *EventPak_Ctor(EventHandle *f)
{
    f->handle = 0;
    f->id = -1;
    return f;
}
