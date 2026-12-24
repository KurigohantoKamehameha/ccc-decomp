#include "game/actor.h"

extern "C" void Actor_SetColorIds(Actor *actor, int first, int second)
{
    actor->glassColorId = first;
    actor->legColorId = second;
}
