#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"

void Event_ShowPicture(Event *event, int id)
{
    if (EventRes_GetCount(event->res, 2) > 0) {
        for (int i = 0; i < 10; i++) {
            EventPicture *picture = EventRes_GetPicture(event->res, i);
            if (picture->bank == id && picture->bank >= 0) {
                Surface_SetResource(&EventRes_GetPicture(event->res, i)->surface, id << 16);
                EventPicture *shown = EventRes_GetPicture(event->res, i);
                shown->surface.flags &= ~g_SurfaceHidden;
                break;
            }
        }
    }
}
