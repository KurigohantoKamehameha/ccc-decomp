#include "game/actor.h"
#include "game/rng.h"

inline int PickPauseDelay(const ActorAiParams *params)
{
    int span = params->pauseDelayMax - params->pauseDelayMin;
    if (!span)
        span = params->pauseDelayMin;
    return params->pauseDelayMin + Rng().Next() % span;
}

extern "C" void Actor_ResetAiPause(Actor *actor)
{
    actor->pauseTimer = PickPauseDelay(actor->aiParams);
}
