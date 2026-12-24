#include "game/actor.h"

extern "C" {
void Actor_GetHeadPos(Actor *, Vec4 *);
Vec4 *Actor_GetRotation(Actor *);
void LookAt_StartMode(ActorMotion *, int, Vec4 *, Vec4 *);

void Actor_StartLookAtMode(Actor *actor, int mode)
{
    Vec4 head;
    ActorMotion *lookAt = &actor->motion;
    Actor_GetHeadPos(actor, &head);
    LookAt_StartMode(&actor->motion, mode, &head, Actor_GetRotation(actor));
}
}
