#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_DisableLookAt(Actor *actor)
{
    LookAt_Disable(&actor->motion);
}
