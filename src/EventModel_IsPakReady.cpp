#include "game/event_model_funcs.h"

extern "C" int Pak_PendingCount(int, int, int, int);

int EventModel_IsPakReady(EventModel *eventModel, int b, int c, int d)
{
    if (!Pak_PendingCount((int)eventModel, b, c, d))
        return 1;
    return 0;
}
