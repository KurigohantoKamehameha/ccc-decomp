#include "game/event.h"

extern "C" {

extern int EventRes_GetCount(void *, int);
extern int *EventRes_GetPicture(void *, int);

int *Event_FindPicture(Event *o, int id)
{
    int i;
    int *e;
    if (o->res && EventRes_GetCount(o->res, 2) > 0) {
        for (i = 0; i < 10; i++) {
            e = EventRes_GetPicture(o->res, i);
            if (e && *e == id && *e >= 0)
                return e;
        }
    }
    return 0;
}
}
