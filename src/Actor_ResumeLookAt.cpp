#include "game/actor_funcs.h"

extern "C" void LookAt_Resume(void *);

void Actor_ResumeLookAt(Actor *actor)
{
    LookAt_Resume(&actor->motion);
}
