#include "game/funcs.h"
#include "game/protos.h"
#include "game/sound.h"

extern "C" {
void Sound_UpdateQueuedSe(struct Sound *o)
{
    if (o->queueDelay > 0)
        o->queueDelay--;
    else if (o->queueDelay == 0) {
        if (o->queuedSe >= 0)
            Sound_PlaySeIndex(o, o->queuedSe, o->queuedSingle, o->queuedFade, o->queuedVolume, o->queuedPan);
        o->queueDelay = -1;
    }
}
}
