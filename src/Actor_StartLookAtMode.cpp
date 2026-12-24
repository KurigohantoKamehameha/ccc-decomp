#include "game/actor_funcs.h"

extern "C" {
void LookAt_StartMode(ActorMotion *, int, Vec4 *, Vec4 *);

void Actor_StartLookAtMode(Actor *actor, int mode)
{
    Vec4 head;
    ActorMotion *lookAt = &actor->motion;
    Actor_GetHeadPos(actor, &head);
    LookAt_StartMode(&actor->motion, mode, &head, (Vec4 *)Actor_GetRotation(actor));
}
}
