#include "game/collision_group_funcs.h"
#include "game/collision_list_funcs.h"
#include "game/collision_list_globals.h"

void CollisionList_Init(void)
{
    CollisionGroup_Init((CollisionGroup *)g_CollisionList);
}

void CollisionList_Clear(void)
{
    CollisionGroup_Clear((CollisionGroup *)g_CollisionList);
}

int CollisionList_Add(int p0, int p1, int p2)
{
    int r0 = (int)CollisionGroup_Add(p0, (char *)(&g_CollisionList), 0, (void *)p2);
    return r0;
}
