#include "game/collision_list_funcs.h"
#include "game/collision_list_globals.h"

extern "C" int CollisionGroup_Clear(void *);

void CollisionList_Clear(void)
{
    CollisionGroup_Clear(g_CollisionList);
}
