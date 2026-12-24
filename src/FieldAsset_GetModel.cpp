extern "C" int AssetTable_GetModel(int);

extern "C" int FieldAsset_GetModel(int a)
{
    return AssetTable_GetModel(a);
}
