#include "game/actor.h"

extern "C" void LookAt_ClearHold(void*);
extern "C" void Actor_ClearLookAtHold(Actor *actor)
{
    LookAt_ClearHold(&actor->motion);
}
