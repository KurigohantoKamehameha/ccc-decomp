extern "C" int AssetTable_SetModel(int, int, int, int);

extern "C" void FieldAsset_SetModel(int a, int b, int c, int d)
{
    AssetTable_SetModel(a, b, c, d);
}
