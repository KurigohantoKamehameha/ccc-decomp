extern "C" int AssetTable_SetCollision(int, int);

extern "C" void FieldAsset_SetCollision(int a, int b)
{
    AssetTable_SetCollision(a, b);
}
