#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_ResumeLookAt(Actor *actor)
{
    LookAt_Resume(&actor->motion);
}
