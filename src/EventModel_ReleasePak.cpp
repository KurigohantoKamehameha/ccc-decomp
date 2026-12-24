#include "game/event_model.h"
#include "game/event_model_funcs.h"

int EventModel_ReleasePak(EventModel *eventModel)
{
    int r0 = EventModel_FreePak(eventModel);
    eventModel->done = 0x1;
    return r0;
}
