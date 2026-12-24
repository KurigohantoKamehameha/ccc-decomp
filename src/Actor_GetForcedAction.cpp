#include "game/actor_funcs.h"

int Actor_GetForcedAction(Actor *actor)
{
    if (!(actor->stateFlags & ACTOR_STATE_HAS_FORCED_ACTION))
        return -1;
    actor->stateFlags &= ~ACTOR_STATE_HAS_FORCED_ACTION;
    return 0xF;
}
