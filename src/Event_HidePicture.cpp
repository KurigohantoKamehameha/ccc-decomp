#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"

void Event_HidePicture(Event *event, int id)
{
    if (EventRes_GetCount(event->res, 2) > 0) {
        for (int i = 0; i < 10; i++) {
            if (EventRes_GetPicture(event->res, i)->bank == id && EventRes_GetPicture(event->res, i)->bank >= 0) {
                EventPicture *picture = EventRes_GetPicture(event->res, i);
                picture->surface.flags |= g_SurfaceHidden;
                break;
            }
        }
    }
}
