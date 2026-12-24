extern "C" int BgField_CreateInstance(int, int, int, int);

extern "C" int BgField_Create(int a, int b, int c, int d)
{
    return BgField_CreateInstance(a, b, c, d);
}
