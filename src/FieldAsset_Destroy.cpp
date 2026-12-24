extern "C" int AssetTable_Destroy(int, int, int, int);

extern "C" void FieldAsset_Destroy(int a, int b, int c, int d)
{
    AssetTable_Destroy(a, b, c, d);
}
