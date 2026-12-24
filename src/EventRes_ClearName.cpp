#include "game/event_file.h"
extern "C" int memset(EventFile *, int, int);

extern "C" int EventRes_ClearName(int p0, EventFile *p1)
{
    int r0 = memset(p1, 0, 0x80);
    p1->id = -1;
    p1->deferred = 0;
    return r0;
}
