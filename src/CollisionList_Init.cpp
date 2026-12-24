#include "game/collision_list_funcs.h"

extern "C" char g_CollisionList[];
extern "C" int CollisionGroup_Init(void *);

void CollisionList_Init(void)
{
    CollisionGroup_Init(g_CollisionList);
}
