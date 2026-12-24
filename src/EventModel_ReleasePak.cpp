#include "game/event_model.h"
#include "game/event_model_funcs.h"

void EventModel_ReleasePak(EventModel *eventModel)
{
    EventModel_FreePak(eventModel);
    eventModel->done = 0x1;
}
