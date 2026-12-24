#include "game/funcs.h"
#include "game/protos.h"
#include "game/collision_group.h"

extern "C" void CollisionGroup_Init(CollisionGroup *group)
{
    DList_Init(&group->list);
}
