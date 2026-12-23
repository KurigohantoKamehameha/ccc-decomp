#include "game/actor.h"

extern "C" void Actor_SetColorIds(Actor *actor, int first, int second)
{
    actor->fA08 = first;
    actor->fA0C = second;
}
