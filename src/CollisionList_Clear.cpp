#include "game/collision_list_funcs.h"

extern "C" char g_CollisionList[];
extern "C" int CollisionGroup_Clear(void *);

void CollisionList_Clear(void)
{
    CollisionGroup_Clear(g_CollisionList);
}
