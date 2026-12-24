#include "game/collision_group.h"
#include "game/collision_group_funcs.h"
#include "game/d_list_funcs.h"

void CollisionGroup_Init(CollisionGroup *group)
{
    DList_Init(&group->list);
}
