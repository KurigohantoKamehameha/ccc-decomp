extern "C" void *BgField_Get(int, int, int, int);
extern "C" void Field_RequestMapPak(void *, int);

extern "C" void BgField_RequestMapPak(int a, int b, int c, int d)
{
    void *p = BgField_Get(a, b, c, d);
    if (p)
        Field_RequestMapPak(p, a);
}
