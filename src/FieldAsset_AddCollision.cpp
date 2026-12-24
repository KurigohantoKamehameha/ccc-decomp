extern "C" int CollisionList_Add(int, int);

extern "C" int FieldAsset_AddCollision(int p0, int arg1, void *arg2)
{
    int r0 = CollisionList_Add(p0, 0);
    return r0;
}
