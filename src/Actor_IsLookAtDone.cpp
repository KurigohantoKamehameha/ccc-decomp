#include "game/actor_funcs.h"

extern "C" {
int LookAt_IsTurnDone(ActorMotion *motion);
}

int Actor_IsLookAtDone(Actor *actor)
{
    return LookAt_IsTurnDone(&actor->motion);
}
