#include "game/actor_funcs.h"

extern "C" {
void CharaRotationList_Clear(void *list);
}

void Actor_ClearRotationList(Actor *actor)
{
    actor->model.rotations = 0;
    CharaRotationList_Clear(&actor->rotations);
}
