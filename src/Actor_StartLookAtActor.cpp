#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

extern "C" {
void Actor_StartLookAtActor(Actor *actor, const AnyVec3 *target, int mode)
{
    ActorMotion *motion = &actor->motion;
    Vec3WA head;
    Actor_GetHeadPos(actor, &head);
    LookAt_StartActorTarget(&actor->motion, mode, (const Vec3W *)&head, (const Vec3W *)Actor_GetRotation(actor));
}
}
