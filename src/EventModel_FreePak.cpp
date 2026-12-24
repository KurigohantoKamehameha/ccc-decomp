#include "game/event_model_funcs.h"

extern "C" int Pak_ReleaseByName(int);
extern "C" int Pak_Release(int);

void EventModel_FreePak(EventModel *eventModel)
{
    int p0 = (int)eventModel;
    Pak_ReleaseByName((p0 + 108));
    Pak_Release((p0 + 108));
}
