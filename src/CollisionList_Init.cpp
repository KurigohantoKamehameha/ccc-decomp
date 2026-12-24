extern "C" char g_CollisionList[];
extern "C" int CollisionGroup_Init(void *);

extern "C" int CollisionList_Init(void)
{
    return CollisionGroup_Init(g_CollisionList);
}
