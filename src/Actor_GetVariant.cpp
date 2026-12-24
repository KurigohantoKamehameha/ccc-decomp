#include "game/actor.h"

extern "C" int Actor_GetVariant(Actor *actor)
{
    return actor->variant;
}
