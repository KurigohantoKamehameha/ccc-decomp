extern "C" void *BgField_Get(int, int, int, int);
extern "C" void BgField_ApplyParam(void *, int);

extern "C" void BgField_ApplyCurrentParam(int a, int b, int c, int d)
{
    void *p = BgField_Get(a, b, c, d);
    if (p)
        BgField_ApplyParam(p, a);
}
