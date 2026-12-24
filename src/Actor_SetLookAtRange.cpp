#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_SetLookAtRange(Actor *actor, float range)
{
    LookAt_SetRange(&actor->motion, range);
}
