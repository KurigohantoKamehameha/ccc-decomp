extern "C" void *BgField_Get(int, int, int, int);
extern "C" void BgField_Load(void *, int);

extern "C" void BgField_Open(int a, int b, int c, int d)
{
    void *p = BgField_Get(a, b, c, d);
    if (p)
        BgField_Load(p, a);
}
