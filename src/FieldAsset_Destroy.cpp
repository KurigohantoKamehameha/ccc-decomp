extern "C" int AssetTable_Destroy();

extern "C" void FieldAsset_Destroy(void)
{
    AssetTable_Destroy();
}
