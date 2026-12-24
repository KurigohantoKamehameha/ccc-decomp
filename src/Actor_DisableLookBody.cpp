#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_DisableLookBody(Actor *actor)
{
    LookAt_DisableBody(&actor->motion);
}
