#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

int Actor_IsLookAtDone(Actor *actor)
{
    return LookAt_IsTurnDone(&actor->motion);
}
