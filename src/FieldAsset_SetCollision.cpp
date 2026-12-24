extern "C" int AssetTable_SetCollision(int, int, int, int);

extern "C" void FieldAsset_SetCollision(int a, int b, int c, int d)
{
    AssetTable_SetCollision(a, b, c, d);
}
