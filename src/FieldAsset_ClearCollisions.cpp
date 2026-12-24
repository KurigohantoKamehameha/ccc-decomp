extern "C" int CollisionList_Clear(int, int, int, int);

extern "C" int FieldAsset_ClearCollisions(int a, int b, int c, int d)
{
    return CollisionList_Clear(a, b, c, d);
}
