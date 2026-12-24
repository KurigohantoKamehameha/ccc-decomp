#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_ResetLookAt(Actor *actor)
{
    LookAt_Reset(&actor->motion);
}
