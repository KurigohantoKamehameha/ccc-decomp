#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_DisableLookYaw(Actor *actor)
{
    LookAt_DisableYaw(&actor->motion);
}
