#include "game/event.h"

extern "C" int EventRes_RefreshCharaPaks(int);

extern "C" int Event_RefreshPaks(Event *p0, int arg1)
{
    int r0 = EventRes_RefreshCharaPaks(((int)p0->res));
    if (r0 == 0) {
        return r0;
    }
    p0->state = 0x2;
    return r0;
}
