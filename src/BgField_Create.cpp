extern "C" int BgField_CreateInstance(int, int, int, int);

extern "C" void BgField_Create(int a, int b, int c, int d)
{
    BgField_CreateInstance(a, b, c, d);
}
