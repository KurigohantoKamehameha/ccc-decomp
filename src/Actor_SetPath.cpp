#include "game/actor.h"

extern "C" int Field_FindPoint(int);
extern "C" int Actor_SetPath(Actor *actor, int p1)
{
    actor->pathFrom = 0;
    actor->pathTo = -1;
    int result = Field_FindPoint(p1);
    actor->pathId = result;
    actor->aiFlags = (actor->aiFlags & -5);
    return result;
}
