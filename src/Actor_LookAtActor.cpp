#include "game/actor_funcs.h"

extern "C" {
void LookAt_SetActorTarget(ActorMotion *motion, int actorId);
}

void Actor_LookAtActor(Actor *actor, const AnyVec3 *position, int actorId)
{
    LookAt_SetActorTarget(&actor->motion, actorId);
}
