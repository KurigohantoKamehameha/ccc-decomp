extern "C" int AssetTable_Clear(int, int, int, int);

extern "C" void FieldAsset_Clear(int a, int b, int c, int d)
{
    AssetTable_Clear(a, b, c, d);
}
