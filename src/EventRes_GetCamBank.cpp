#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"

EventHandle *EventRes_GetCamBank(EventRes *res, int index)
{
    if (index >= 10) {
        return 0;
    }
    return &res->camBanks[index];
}
