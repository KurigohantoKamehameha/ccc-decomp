extern "C" int AssetTable_GetCollision(int, int, int, int);

extern "C" int FieldAsset_GetCollision(int a, int b, int c, int d)
{
    return AssetTable_GetCollision(a, b, c, d);
}
