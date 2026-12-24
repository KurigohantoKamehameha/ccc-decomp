#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"

int Event_RefreshPaks(Event *p0, int arg1)
{
    int r0 = EventRes_RefreshCharaPaks(p0->res, arg1);
    if (r0 == 0) {
        return r0;
    }
    p0->state = 0x2;
    return r0;
}
