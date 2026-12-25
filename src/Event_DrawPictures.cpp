#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/surface_funcs.h"

void Event_DrawPictures(Event *event)
{
    if (EventRes_GetCount(event->res, 2) > 0) {
        for (int i = 0; i < EventRes_GetCount(event->res, 2); i++) {
            EventPicture *picture = EventRes_GetPicture(event->res, i);
            if (picture && picture->bank >= 0) {
                if (picture->negatePriority)
                    Surface_NegatePriority(&picture->surface);
                Surface_Draw(&picture->surface);
                if (picture->negatePriority)
                    Surface_RestorePriority(&picture->surface);
            }
        }
    }
}
