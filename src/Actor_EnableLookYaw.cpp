#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_EnableLookYaw(Actor *actor)
{
    LookAt_EnableYaw(&actor->motion);
}
