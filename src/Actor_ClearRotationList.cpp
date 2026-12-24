#include "game/actor.h"

extern "C" int CharaRotationList_Clear(void*);
extern "C" int Actor_ClearRotationList(Actor *actor)
{
    actor->resource.rotations = 0;
    int result = CharaRotationList_Clear(((char *)&actor->rotations));
    return result;
}
