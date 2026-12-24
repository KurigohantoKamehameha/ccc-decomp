#include "game/actor_funcs.h"
#include "game/chara_rotation_list_funcs.h"

void Actor_ClearRotationList(Actor *actor)
{
    actor->model.rotations = 0;
    CharaRotationList_Clear(&actor->rotations);
}
