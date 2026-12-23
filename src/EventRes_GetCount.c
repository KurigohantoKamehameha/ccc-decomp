#include "game/event_res.h"

int EventRes_GetCount(EventRes *o, unsigned int kind)
{
    int r = 0;
    switch (kind) {
    case 8: return o->handleCount;
    case 0: return o->modelCount;
    case 1: return o->textureCount;
    case 2: return o->textureBankCount;
    case 3: return o->pictureCount;
    case 4: return o->motionPakCount;
    case 5: return o->camBankCount;
    case 6: return o->f2CEC;
    case 7: r = o->actorCount; break;
    }
    return r;
}
