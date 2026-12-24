#include "game/actor.h"

extern "C" void Actor_UpdateBusyState(Actor *actor)
{
    actor->stateFlags &= ~(ACTOR_STATE_FREE | ACTOR_STATE_BUSY);
    if (actor->options & 0xDD0)
        actor->stateFlags |= ACTOR_STATE_BUSY;
    else
        actor->stateFlags |= ACTOR_STATE_FREE;
}
