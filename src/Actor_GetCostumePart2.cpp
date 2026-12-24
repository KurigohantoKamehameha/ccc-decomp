#include "game/actor.h"

extern "C" int Actor_GetCostumePart2(Actor *actor)
{
    return actor->costumeTextures.part2;
}
