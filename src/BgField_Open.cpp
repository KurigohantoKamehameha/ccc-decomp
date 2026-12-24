extern "C" void *BgField_Get(int);
extern "C" void BgField_Load(void *, int);

extern "C" void BgField_Open(int a)
{
    void *p = BgField_Get(a);
    if (p)
        BgField_Load(p, a);
}
