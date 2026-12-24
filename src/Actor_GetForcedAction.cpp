#include "game/actor.h"

extern "C" int Actor_GetForcedAction(Actor *actor)
{
    if (!(actor->stateFlags & 0x8000))
        return -1;
    actor->stateFlags &= ~0x8000;
    return 0xF;
}
