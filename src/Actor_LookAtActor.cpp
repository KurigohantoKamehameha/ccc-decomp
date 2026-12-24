#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_LookAtActor(Actor *actor, const AnyVec3 *position, int actorId)
{
    LookAt_SetActorTarget(&actor->motion, actorId);
}
