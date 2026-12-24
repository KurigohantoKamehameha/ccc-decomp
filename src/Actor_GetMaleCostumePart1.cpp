#include "game/actor.h"

extern "C" int Actor_GetMaleCostumePart1(Actor *actor)
{
    return actor->costumeTextures.part1;
}
