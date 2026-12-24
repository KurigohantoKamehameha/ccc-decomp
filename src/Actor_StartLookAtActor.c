#include "game/actor_funcs.h"

void LookAt_StartActorTarget(ActorMotion *, int, Vec3WA *, int);

void Actor_StartLookAtActor(Actor *actor, const AnyVec3 *target, int mode)
{
    ActorMotion *motion = &actor->motion;
    Vec3WA head;
    Actor_GetHeadPos(actor, &head);
    LookAt_StartActorTarget(&actor->motion, mode, &head, Actor_GetRotation(actor));
}
