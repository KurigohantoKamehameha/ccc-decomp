#include "game/actor_funcs.h"

void Actor_ClearFollow(Actor *actor)
{
    actor->followFlags = 0;
}
