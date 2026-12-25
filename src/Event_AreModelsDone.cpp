#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/event_model_funcs.h"

int Event_AreModelsDone(Event *event)
{
    int done = 0;
    int count = 0;
    for (int i = 0; i < 10; i++) {
        if (EventRes_GetModel(event->res, i)->model && EventRes_GetModel(event->res, i)->f0 >= 0 &&
            EventModel_IsDone((EventModel *)EventRes_GetModel(event->res, i)->model)) {
            count++;
        }
    }
    if (count == EventRes_GetCount(event->res, 10)) {
        done = 1;
    }
    return done;
}
