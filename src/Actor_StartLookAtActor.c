#include "game/actor.h"

void Actor_GetHeadPos(Actor *, Vec3WA *);
int Actor_GetRotation(Actor *);
void LookAt_StartActorTarget(ActorMotion *, int, Vec3WA *, int);

void Actor_StartLookAtActor(Actor *actor, Actor *target, int mode)
{
    ActorMotion *motion = &actor->motion;
    Vec3WA head;
    Actor_GetHeadPos(actor, &head);
    LookAt_StartActorTarget(&actor->motion, mode, &head, Actor_GetRotation(actor));
}
