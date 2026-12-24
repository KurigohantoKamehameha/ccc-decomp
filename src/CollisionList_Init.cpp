extern "C" char g_CollisionList[];
extern "C" int CollisionGroup_Init(void *);

extern "C" int CollisionList_Init(int arg0, int arg1, int arg2, int arg3)
{
    return CollisionGroup_Init(g_CollisionList);
}
