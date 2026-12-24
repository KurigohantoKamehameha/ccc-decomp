extern "C" int AssetTable_SetModel(int, int, int, int);

extern "C" int FieldAsset_SetModel(int a, int b, int c, int d)
{
    return AssetTable_SetModel(a, b, c, d);
}
