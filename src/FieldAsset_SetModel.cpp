extern "C" int AssetTable_SetModel(int, int);

extern "C" void FieldAsset_SetModel(int a, int b)
{
    AssetTable_SetModel(a, b);
}
