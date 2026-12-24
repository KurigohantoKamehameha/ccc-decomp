extern "C" int AssetTable_Create(int, int, int, int);

extern "C" int FieldAsset_Create(int a, int b, int c, int d)
{
    return AssetTable_Create(a, b, c, d);
}
