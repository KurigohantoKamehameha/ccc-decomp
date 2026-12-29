#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_InitLookAtNpc(Actor *actor, int charaId)
{
    ActorMotion *motion = &actor->motion;
    actor->model.shapeMotion = motion;
    LookAt_Init(motion, 10.0f, &actor->model, actor, charaId);
    LookAt_SetPendingFlag1(motion);
}
