#include "game/actor.h"

extern "C" void Actor_SetDrawDistance(Actor *actor, float drawDistance)
{
    actor->drawDistance = drawDistance;
}
