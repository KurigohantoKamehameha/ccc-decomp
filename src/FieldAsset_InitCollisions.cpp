extern "C" int CollisionList_Init(int, int, int, int);

extern "C" void FieldAsset_InitCollisions(int a, int b, int c, int d)
{
    CollisionList_Init(a, b, c, d);
}
