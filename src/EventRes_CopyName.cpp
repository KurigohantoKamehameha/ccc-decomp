#include "game/event_file.h"

extern "C" int memcpy(EventFile *, EventFile *, int);

extern "C" int EventRes_CopyName(int p0, EventFile *p1, EventFile *p2)
{
    int r0 = memcpy(p1, p2, 0x80);
    p1->deferred = p2->deferred;
    p1->id = p2->id;
    return r0;
}
