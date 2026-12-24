#include "game/event_res.h"

extern "C" {
int EventRes_GetCount(EventRes *o, unsigned int kind)
{
    int r = 0;
    switch (kind) {
    case 8:
        return o->pakCount;
    case 0:
        return o->modelCount;
    case 1:
        return o->textureCount;
    case 2:
        return o->pictureCount;
    case 3:
        return o->motionCount;
    case 4:
        return o->effectFileCount;
    case 5:
        return o->soundBankCount;
    case 6:
        return o->camBankCount;
    case 7:
        r = o->actorCount;
        break;
    }
    return r;
}
}
