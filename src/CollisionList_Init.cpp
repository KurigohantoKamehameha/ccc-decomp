#include "game/collision_list_funcs.h"
#include "game/collision_list_globals.h"

extern "C" int CollisionGroup_Init(void *);

void CollisionList_Init(void)
{
    CollisionGroup_Init(g_CollisionList);
}
