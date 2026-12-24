#include "game/event.h"
#include "game/event_funcs.h"
#include "game/surface_funcs.h"

extern "C" {
typedef struct Slot {
    int id;
    char pad4[0xC];
    char surface[0x44 - 0x10];
    unsigned int flags;
} Slot;

extern unsigned int g_SurfaceHidden;
int EventRes_GetCount(void *res, int a);
Slot *EventRes_GetPicture(void *res, int i);

void Event_ShowPicture(Event *e, int id)
{
    if (EventRes_GetCount(e->res, 2) > 0) {
        int i;
        for (i = 0; i < 10; i++) {
            Slot *sl0 = EventRes_GetPicture(e->res, i);
            if (sl0->id == id && sl0->id >= 0) {
                Surface_SetResource((Surface *)(EventRes_GetPicture(e->res, i)->surface), id << 16);
                {
                    Slot *sl = EventRes_GetPicture(e->res, i);
                    sl->flags &= ~g_SurfaceHidden;
                }
                break;
            }
        }
    }
}
}
