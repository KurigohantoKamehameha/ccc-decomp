#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_SetLookAtHold(Actor *actor)
{
    LookAt_SetHold(&actor->motion);
}
