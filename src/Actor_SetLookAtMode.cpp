#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_SetLookAtMode(Actor *actor, int mode)
{
    LookAt_SetMode(&actor->motion, mode);
}
