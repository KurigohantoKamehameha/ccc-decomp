#include "game/actor.h"

extern "C" int Actor_GetLegColorId(Actor *actor)
{
    return actor->legColorId;
}
