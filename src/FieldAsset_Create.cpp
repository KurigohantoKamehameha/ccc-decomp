extern "C" int AssetTable_Create(int, int, int, int);

extern "C" void FieldAsset_Create(int a, int b, int c, int d)
{
    AssetTable_Create(a, b, c, d);
}
