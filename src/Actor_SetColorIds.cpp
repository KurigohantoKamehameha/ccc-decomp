#include "game/actor_funcs.h"

void Actor_SetColorIds(Actor *actor, int first, int second)
{
    actor->glassColorId = first;
    actor->legColorId = second;
}
