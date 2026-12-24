#include "game/collision_list_funcs.h"

extern "C" char g_CollisionList[];
extern "C" int CollisionGroup_Init(void *);

int CollisionList_Init(int arg0, int arg1, int arg2, int arg3)
{
    return CollisionGroup_Init(g_CollisionList);
}
