#include "game/actor_funcs.h"
#include "game/field_funcs.h"

void Actor_SetPath(Actor *actor, const char *name)
{
    actor->pathFrom = 0;
    actor->pathTo = -1;
    actor->pathId = Field_FindPoint((int)name);
    actor->aiFlags = actor->aiFlags & ~4;
}
