extern "C" int CollisionList_Clear();

extern "C" void FieldAsset_ClearCollisions(void)
{
    CollisionList_Clear();
}
