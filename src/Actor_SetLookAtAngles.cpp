#include "game/actor_funcs.h"

extern "C" {
void LookAt_SetAngles(ActorMotion *motion, int time, int mode, float x, float y, float z);
}

void Actor_SetLookAtAngles(Actor *actor, int time, int mode, float x, float y, float z)
{
    LookAt_SetAngles(&actor->motion, time, mode, x, y, z);
}
