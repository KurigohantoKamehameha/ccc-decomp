#include "game/actor.h"

extern "C" int Actor_GetCostumePart0(Actor *actor)
{
    return actor->costumeTextures.current;
}
