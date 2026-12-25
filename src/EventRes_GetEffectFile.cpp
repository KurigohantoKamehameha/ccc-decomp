#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"

EventEffectFile *EventRes_GetEffectFile(EventRes *res, int index)
{
    if (index >= 15) {
        return 0;
    }
    return &res->effectFiles[index];
}
