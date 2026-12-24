#include "game/event_funcs.h"
#include "game/pak_funcs.h"

int Event_IsPakReady(Event *event)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}
