#include "game/actor_funcs.h"

extern "C" {
int Field_FindPoint(const char *name);
}

void Actor_SetPath(Actor *actor, const char *name)
{
    actor->pathFrom = 0;
    actor->pathTo = -1;
    actor->pathId = Field_FindPoint(name);
    actor->aiFlags = actor->aiFlags & ~4;
}
