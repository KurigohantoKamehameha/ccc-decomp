#include "game/event_model.h"

extern "C" int EventModel_FreePak();

extern "C" int EventModel_ReleasePak(EventModel *p0)
{
    int r0 = EventModel_FreePak();
    p0->done = 0x1;
    return r0;
}
