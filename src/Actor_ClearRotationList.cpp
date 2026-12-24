#include "game/actor.h"

extern "C" int CharaRotationList_Clear(void*);
extern "C" int Actor_ClearRotationList(Actor *actor)
{
    actor->model.rotations = 0;
    int result = CharaRotationList_Clear(&actor->rotations);
    return result;
}
