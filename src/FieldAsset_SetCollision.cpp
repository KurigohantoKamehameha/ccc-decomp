extern "C" int AssetTable_SetCollision(int, int, int, int);

extern "C" int FieldAsset_SetCollision(int a, int b, int c, int d)
{
    return AssetTable_SetCollision(a, b, c, d);
}
