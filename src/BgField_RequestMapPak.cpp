extern "C" void *BgField_Get(int);
extern "C" void Field_RequestMapPak(void *, int);

extern "C" void BgField_RequestMapPak(int a)
{
    void *p = BgField_Get(a);
    if (p)
        Field_RequestMapPak(p, a);
}
