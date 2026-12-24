#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_SetLookAtAngles(Actor *actor, int time, int mode, float x, float y, float z)
{
    LookAt_SetAngles(&actor->motion, time, mode, x, y, z);
}
