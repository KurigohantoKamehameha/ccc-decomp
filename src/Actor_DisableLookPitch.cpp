#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_DisableLookPitch(Actor *actor)
{
    LookAt_DisablePitch(&actor->motion);
}
