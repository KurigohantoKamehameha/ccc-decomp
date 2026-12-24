#include "game/actor.h"

extern "C" int Actor_GetFemaleCostumePart1(Actor *actor)
{
    return actor->costumeTextures.part1;
}
