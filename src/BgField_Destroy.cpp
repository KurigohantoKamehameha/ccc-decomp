extern "C" int BgField_DestroyInstance(int, int, int, int);

extern "C" void BgField_Destroy(int a, int b, int c, int d)
{
    BgField_DestroyInstance(a, b, c, d);
}
