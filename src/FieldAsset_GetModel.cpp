extern "C" int AssetTable_GetModel(int, int, int, int);

extern "C" int FieldAsset_GetModel(int a, int b, int c, int d)
{
    return AssetTable_GetModel(a, b, c, d);
}
