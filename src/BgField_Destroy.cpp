extern "C" int BgField_DestroyInstance(int, int, int, int);

extern "C" int BgField_Destroy(int a, int b, int c, int d)
{
    return BgField_DestroyInstance(a, b, c, d);
}
