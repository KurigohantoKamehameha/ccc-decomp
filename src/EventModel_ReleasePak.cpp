#include "game/event_model.h"

extern "C" int EventModel_FreePak();

extern "C" int EventModel_ReleasePak(EventModel *eventModel)
{
    int r0 = EventModel_FreePak();
    eventModel->done = 0x1;
    return r0;
}
