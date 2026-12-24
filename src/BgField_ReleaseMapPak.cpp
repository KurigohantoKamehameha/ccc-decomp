extern "C" void *BgField_Get(void);
extern "C" void Field_ReleaseMapPak(void *);

extern "C" void BgField_ReleaseMapPak(void)
{
    void *p = BgField_Get();
    if (p)
        Field_ReleaseMapPak(p);
}
