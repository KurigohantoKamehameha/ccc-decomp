#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"

EventPicture *EventRes_GetPicture(EventRes *res, int index)
{
    if (index >= 10) {
        return 0;
    }
    return &res->pictures[index];
}
