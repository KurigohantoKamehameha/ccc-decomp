#include "game/actor.h"

extern "C" void Actor_UpdateBusyState(Actor *actor)
{
    actor->stateFlags &= ~3;
    if (actor->options & 0xDD0)
        actor->stateFlags |= 2;
    else
        actor->stateFlags |= 1;
}
