#include "game/actor.h"

extern "C" int rand(void);
extern "C" void FieldEffect_Delete(void *);
inline int PickDashDelay(const ActorAiParams *params)
{
    int span = params->dashDelayMax - params->dashDelayMin;
    if (!span)
        span = params->dashDelayMin;
    return params->dashDelayMin + rand() % span;
}

extern "C" void Actor_ResetAiDash(Actor *actor)
{
    actor->dashTimer = PickDashDelay(actor->aiParams);
    actor->aiFlags &= ~ACTOR_AI_DASH;
    if ((void *)actor->fx) {
        FieldEffect_Delete((void *)actor->fx);
        actor->fx = 0;
    }
    actor->speedScale = 1.0f;
}
