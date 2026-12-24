#include "game/collision_list_funcs.h"

extern "C" char g_CollisionList[];
extern "C" int CollisionGroup_Clear(void *);

int CollisionList_Clear(int arg0, int arg1, int arg2, int arg3)
{
    return CollisionGroup_Clear(g_CollisionList);
}
