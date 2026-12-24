#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"

extern "C" {
int *Event_FindPicture(Event *o, int id)
{
    int i;
    int *e;
    if (o->res && EventRes_GetCount(o->res, 2) > 0) {
        for (i = 0; i < 10; i++) {
            e = (int *)EventRes_GetPicture((int)o->res, i);
            if (e && *e == id && *e >= 0)
                return e;
        }
    }
    return 0;
}
}
