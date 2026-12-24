extern "C" int CollisionList_Clear(int, int, int, int);

extern "C" void FieldAsset_ClearCollisions(int a, int b, int c, int d)
{
    CollisionList_Clear(a, b, c, d);
}
