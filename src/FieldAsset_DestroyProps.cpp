extern "C" int PropTable_Destroy();

extern "C" void FieldAsset_DestroyProps(void)
{
    PropTable_Destroy();
}
