extern "C" char g_CollisionList[];
extern "C" int CollisionGroup_Clear(void *);

extern "C" int CollisionList_Clear(void)
{
    return CollisionGroup_Clear(g_CollisionList);
}
