#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/event_model_funcs.h"

void Event_PlayModels(Event *event)
{
    for (int i = 0; i < 10; i++) {
        if (EventRes_GetModel(event->res, i)->model && EventRes_GetModel(event->res, i)->f0 >= 0) {
            EventModel_Play((EventModel *)EventRes_GetModel(event->res, i)->model);
        }
    }
}
