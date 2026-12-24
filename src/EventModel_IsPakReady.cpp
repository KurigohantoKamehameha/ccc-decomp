#include "game/event_model_funcs.h"
#include "game/pak_funcs.h"

int EventModel_IsPakReady(EventModel *eventModel)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}
