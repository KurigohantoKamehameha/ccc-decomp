#include "game/actor.h"

extern "C" int Actor_GetAccessoryFlags(Actor *actor)
{
    return actor->accessoryFlags;
}
