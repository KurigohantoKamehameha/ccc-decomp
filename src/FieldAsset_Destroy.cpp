extern "C" int AssetTable_Destroy(int, int, int, int);

extern "C" int FieldAsset_Destroy(int a, int b, int c, int d)
{
    return AssetTable_Destroy(a, b, c, d);
}
