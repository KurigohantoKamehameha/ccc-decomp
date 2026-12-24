#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_ClearLookAtHold(Actor *actor)
{
    LookAt_ClearHold(&actor->motion);
}
