#include "game/actor_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/libc_funcs.h"

inline int PickDashDelay(const ActorAiParams *params)
{
    int span = params->dashDelayMax - params->dashDelayMin;
    if (!span)
        span = params->dashDelayMin;
    return params->dashDelayMin + rand() % span;
}

void Actor_ResetAiDash(Actor *actor)
{
    actor->dashTimer = PickDashDelay(actor->aiParams);
    actor->aiFlags &= ~ACTOR_AI_DASH;
    if ((void *)actor->fx) {
        FieldEffect_Delete((int)((void *)actor->fx));
        actor->fx = 0;
    }
    actor->speedScale = 1.0f;
}
