#include "game/event.h"
#include "game/event_funcs.h"

extern "C" {
typedef struct Slot {
    int id;
    char pad4[0x40];
    unsigned int flags;
} Slot;

extern unsigned int g_SurfaceHidden;
int EventRes_GetCount(void *res, int a);
Slot *EventRes_GetPicture(void *res, int i);

void Event_HidePicture(Event *e, int id)
{
    if (EventRes_GetCount(e->res, 2) > 0) {
        int i;
        for (i = 0; i < 10; i++) {
            if (EventRes_GetPicture(e->res, i)->id == id && EventRes_GetPicture(e->res, i)->id >= 0) {
                Slot *sl = EventRes_GetPicture(e->res, i);
                sl->flags |= g_SurfaceHidden;
                break;
            }
        }
    }
}
}
