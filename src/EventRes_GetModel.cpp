#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"

EventModelEntry *EventRes_GetModel(EventRes *res, int index)
{
    if (index >= 10) {
        return 0;
    }
    return &res->models[index];
}
