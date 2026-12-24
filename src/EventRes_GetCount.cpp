#include "game/event_res.h"
#include "game/event_res_funcs.h"

extern "C" {
int EventRes_GetCount(EventRes *eventRes, unsigned int kind)
{
    int r = 0;
    switch (kind) {
    case 8:
        return eventRes->pakCount;
    case 0:
        return eventRes->modelCount;
    case 1:
        return eventRes->textureCount;
    case 2:
        return eventRes->pictureCount;
    case 3:
        return eventRes->motionCount;
    case 4:
        return eventRes->effectFileCount;
    case 5:
        return eventRes->soundBankCount;
    case 6:
        return eventRes->camBankCount;
    case 7:
        r = eventRes->actorCount;
        break;
    }
    return r;
}
}
