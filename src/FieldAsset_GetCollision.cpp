extern "C" int AssetTable_GetCollision(int);

extern "C" int FieldAsset_GetCollision(int a)
{
    return AssetTable_GetCollision(a);
}
