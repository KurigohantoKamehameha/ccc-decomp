extern "C" int CollisionList_Init(int, int, int, int);

extern "C" int FieldAsset_InitCollisions(int a, int b, int c, int d)
{
    return CollisionList_Init(a, b, c, d);
}
