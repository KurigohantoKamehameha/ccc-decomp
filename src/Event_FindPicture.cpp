#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"

EventPicture *Event_FindPicture(Event *event, int id)
{
    if (event->res && EventRes_GetCount(event->res, 2) > 0) {
        for (int i = 0; i < 10; i++) {
            EventPicture *picture = EventRes_GetPicture(event->res, i);
            if (picture && picture->bank == id && picture->bank >= 0) {
                return picture;
            }
        }
    }
    return 0;
}
