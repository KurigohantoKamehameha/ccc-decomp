extern "C" int AssetTable_Clear(int, int, int, int);

extern "C" int FieldAsset_Clear(int a, int b, int c, int d)
{
    return AssetTable_Clear(a, b, c, d);
}
