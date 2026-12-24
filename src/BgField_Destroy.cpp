extern "C" int BgField_DestroyInstance();

extern "C" void BgField_Destroy(void)
{
    BgField_DestroyInstance();
}
