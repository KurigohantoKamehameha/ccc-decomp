#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_EnableLookBody(Actor *actor)
{
    LookAt_EnableBody(&actor->motion);
}
