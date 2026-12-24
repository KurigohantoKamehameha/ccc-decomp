#include "game/actor_funcs.h"

extern "C" {
void LookAt_Init(float, ActorMotion *, Model *, Actor *, int);
void LookAt_SetPendingFlag1(ActorMotion *);

void Actor_InitLookAtNpc(Actor *actor, int mode)
{
    ActorMotion *motion = &actor->motion;
    actor->model.shapeMotion = motion;
    LookAt_Init(10.0f, motion, &actor->model, actor, mode);
    LookAt_SetPendingFlag1(motion);
}
}
