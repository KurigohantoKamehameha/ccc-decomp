#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"

int Event_HasEffectFile(Event *event, int id)
{
    int found = 0;
    int i;
    if (EventRes_GetCount(event->res, 4) > 0) {
        for (i = 0; i < 15; i++) {
            if ((int)EventRes_GetEffectFile(event->res, i)->data == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
