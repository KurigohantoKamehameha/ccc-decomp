#include "game/actor_funcs.h"

extern "C" {
void LookAt_Init(ActorMotion *, float, Model *, Actor *, int);
void LookAt_SetPendingFlag1(ActorMotion *);

void Actor_InitLookAtNpc(Actor *actor, int mode)
{
    ActorMotion *motion = &actor->motion;
    actor->model.shapeMotion = motion;
    LookAt_Init(motion, 10.0f, &actor->model, actor, mode);
    LookAt_SetPendingFlag1(motion);
}
}
