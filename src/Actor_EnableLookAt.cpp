#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_EnableLookAt(Actor *actor)
{
    LookAt_Enable(&actor->motion);
}
