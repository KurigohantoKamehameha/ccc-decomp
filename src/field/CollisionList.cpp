#include "game/addr.h"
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

Addr CollisionList_Add(Addr data, int unused, Addr matrix)
{
    Addr result = (Addr)CollisionGroup_Add(data, (char *)(&g_CollisionList), 0, (void *)matrix);
    return result;
}
