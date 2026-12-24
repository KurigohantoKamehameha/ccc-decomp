#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

extern "C" {
void Actor_StartLookAtMode(Actor *actor, int mode)
{
    Vec4 head;
    ActorMotion *lookAt = &actor->motion;
    Actor_GetHeadPos(actor, &head);
    LookAt_StartMode(&actor->motion, mode, (const Vec3W *)&head, (const Vec3W *)(Vec4 *)Actor_GetRotation(actor));
}
}
