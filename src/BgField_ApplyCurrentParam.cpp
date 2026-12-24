extern "C" void *BgField_Get(int);
extern "C" void BgField_ApplyParam(void *, int);

extern "C" void BgField_ApplyCurrentParam(int a)
{
    void *p = BgField_Get(a);
    if (p)
        BgField_ApplyParam(p, a);
}
